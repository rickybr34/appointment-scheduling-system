#include "AppointmentManager.h"
#include "Waitlist.h"
#include <algorithm>
#include <cctype>

// lowercases a copy of text so name comparisons ignore case
static std::string toLower(std::string text) {
    for (char& c : text) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return text;
}

// true if text begins with prefix
static bool startsWith(const std::string& text, const std::string& prefix) {
    return text.substr(0, prefix.size()) == prefix;
}

// true if the persons first, last, or full name starts with normalizedQuery (already lowercase)
static bool nameStartsWith(const Person& person, const std::string& normalizedQuery) {
    // checking the full name also covers the first name, since the full name begins with it
    return startsWith(toLower(person.getFullName()), normalizedQuery) ||
           startsWith(toLower(person.getLastName()), normalizedQuery);
}

// returns the map's IDs in ascending order
template <typename T>  // T is Patient or Provider
static std::vector<int> getIDsInOrder(const std::unordered_map<int, T>& people) {
    std::vector<int> ids;
    // each entry is [id, person]
    for (const auto& entry : people) {
        ids.push_back(entry.first);
    }
    std::sort(ids.begin(), ids.end());
    return ids;
}

// returns everyone whose first, last, or full name starts with query, sorted by ID
template <typename T>
static std::vector<const T*> searchByName(const std::unordered_map<int, T>& people, const std::string& query) {
    std::vector<const T*> matches;
    const std::string normalizedQuery = toLower(AppointmentManager::trimWhitespace(query));
    // an empty string starts every name, so stop here
    if (normalizedQuery.empty()) {
        return matches;
    }
    for (int id : getIDsInOrder(people)) {
        const T& person = people.at(id);
        if (nameStartsWith(person, normalizedQuery)) {
            matches.push_back(&person);
        }
    }
    return matches;
}

// returns everyone whose phone equals query, sorted by ID
template <typename T>
static std::vector<const T*> searchByPhone(const std::unordered_map<int, T>& people, const std::string& query) {
    std::vector<const T*> matches;
    const std::string phone = AppointmentManager::trimWhitespace(query);
    // the query must use the same XXX-XXX-XXXX format as stored phones
    if (!Contact::isPhoneValid(phone)) {
        return matches;
    }
    for (int id : getIDsInOrder(people)) {
        const T& person = people.at(id);
        if (person.getContact().getPhoneNum() == phone) {
            matches.push_back(&person);
        }
    }
    return matches;
}

// returns the person stored under id, or nullptr if there is none
template <typename T>  // T is Patient or Provider
static const T* findById(const std::unordered_map<int, T>& people, int id) {
    auto it = people.find(id);
    if (it == people.end()) {
        return nullptr;
    }
    return &it->second;  // it->first is the ID, it->second is the person
}

// removes any whitespace from user input before or after their first and last name
// middle spaces are kept for example, someone with 2 first names like "Sara Rose"
std::string AppointmentManager::trimWhitespace(const std::string& text) {
    const std::string whitespace = " \t\n\r\f\v";
    const std::size_t start = text.find_first_not_of(whitespace);
    if (start == std::string::npos) {
        return "";  // empty or all whitespace
    }
    const std::size_t end = text.find_last_not_of(whitespace);
    return text.substr(start, end - start + 1);
}

int AppointmentManager::addPatient(const std::string& firstName, const std::string& lastName, const Contact& contact) {
    // input validation before assigning new id
    const std::string first = trimWhitespace(firstName);
    const std::string last = trimWhitespace(lastName);
    const std::string phone = trimWhitespace(contact.getPhoneNum());
    if (first.empty() || last.empty()) {
        return -1;
    }
    if (!Contact::isPhoneValid(phone)){
        return -1;
    }
    // store the trimmed phone so searching by phone finds this patient
    const Contact trimmedContact(phone, contact.getAddress(), contact.getEmail());
    int id = m_nextPatientId++;
    m_patients.insert({id, Patient(id, first, last, trimmedContact)});
    return id;
}

bool AppointmentManager::removePatient(int patientID) {
    auto patient = m_patients.find(patientID);

    if (patient == m_patients.end()) {
        return false;
    }

    // Check if this patient has any appointments and free timeslots from provider
    for (const Appointment& appointment : m_appointments) {
        if (appointment.getPatientID() == patientID && appointment.getStatus() == AppointmentStatus::Scheduled) {
            auto provider = m_providers.find(appointment.getProviderID());
            if (provider != m_providers.end()) {
                provider->second.freeSlots(appointment.getDateTime(), appointment.getDurationMinutes());
            }
        }
    }
    // Delete their appointments by moving every appointment we keep to the front,
    // then cutting off whatever is left over at the end

    // true if appointment is someone elses, so we keep
    auto belongsToOtherPatient = [patientID](const Appointment& appointment) {
        return appointment.getPatientID() != patientID;
    };

    std::size_t keepApptCount = 0;  // index where the next kept appointment (not belonging to deleted patients) moves to
    for (std::size_t i = 0; i < m_appointments.size(); i++) {
        if (belongsToOtherPatient(m_appointments[i])) {
            m_appointments[keepApptCount] = m_appointments[i];
            keepApptCount++;
        }
    }
    // remove the rest \ after the kept appointments
    m_appointments.erase(m_appointments.begin() + keepApptCount, m_appointments.end());
    m_patients.erase(patient);
    return true;
}

int AppointmentManager::addProvider(const std::string& firstName, const std::string& lastName, const Contact& contact) {
    const std::string first = trimWhitespace(firstName);
    const std::string last = trimWhitespace(lastName);
    const std::string phone = trimWhitespace(contact.getPhoneNum());
    if (first.empty() || last.empty() || !Contact::isPhoneValid(phone)) {
        return -1;
    }
    // store the trimmed phone so searching by phone finds this provider
    const Contact trimmedContact(phone, contact.getAddress(), contact.getEmail());
    int id = m_nextProviderId++;
    m_providers.insert({id, Provider(id, first, last, trimmedContact)});
    return id;
}

bool AppointmentManager::removeProvider(int providerID) {
    auto provider = m_providers.find(providerID);

    if (provider == m_providers.end()) {
        return false;
    }

    // Check if this provider has any appointment records
    for (const Appointment& appointment : m_appointments) {
        if (appointment.getProviderID() == providerID) {
            return false;
        }
    }

    m_providers.erase(provider);
    return true;
}

bool AppointmentManager::addAvailability(int providerID, const DateTime& start, const DateTime& end) {
    auto it = m_providers.find(providerID);
    if (it == m_providers.end()) {
        return false;
    }
    bool sameDay = start.year == end.year && start.month == end.month && start.day == end.day;
    const DateTime midnight = DateTime{start.year, start.month, start.day, 23, 59}.plusMinutes(1);
    if ((!sameDay && !(end == midnight)) || !(start < end)) {
        return false;
    }
    for (DateTime time = start; time < end; time = time.plusMinutes(SLOT_MINUTES)) {
        it->second.addAvailability(TimeSlot(time));
    }
    return true;
}

std::vector<DateTime> AppointmentManager::getAvailableTimes(int providerID, AppointmentType type) const {
    auto it = m_providers.find(providerID);
    if (it == m_providers.end()) {
        return {};
    }
    return it->second.getAvailableStartTimes(getDurationMinutes(type));
}

std::vector<DateTime> AppointmentManager::getProviderWorkingTimes(int providerID, const DateTime& date, AppointmentType type) const {
    auto it = m_providers.find(providerID);
    if (it == m_providers.end()) {
        return {};
    }

    int duration = getDurationMinutes(type);

    return it->second.getWorkingTimes(date, duration);
}

int AppointmentManager::bookAppt(int patientID, int providerID, const DateTime& start, AppointmentType type) {
    if (m_patients.find(patientID) == m_patients.end()) {
        return -1;
    }
    auto provider = m_providers.find(providerID);
    if (provider == m_providers.end()) {
        return -1;
    }
    if (!provider->second.bookSlots(start, getDurationMinutes(type))) {
        return -1;
    }
    int id = m_nextAppointmentId++;
    m_appointments.emplace_back(id, patientID, providerID, start, type);
    return id;
}

int AppointmentManager::addApptWaitlist(int patientID, int providerID, const DateTime& start, AppointmentType type) {
    if (m_patients.find(patientID) == m_patients.end()) {
        return -1;
    }
    auto provider = m_providers.find(providerID);
    if (provider == m_providers.end()) {
        return -1;
    }

    int id = m_nextAppointmentId++;

    Appointment appointment(id, patientID, providerID, start, type);

    appointment.setStatus(AppointmentStatus::Waitlisted);

    m_appointments.push_back(appointment);

    return id;
}

const std::unordered_map<int, Patient>& AppointmentManager::getPatients() const {
    return m_patients;
}

// returns a new sorted list of patient IDs in ascending order
std::vector<int> AppointmentManager::getPatientIDsInOrder() const {
    return getIDsInOrder(m_patients);
}

std::vector<const Patient*> AppointmentManager::searchPatientsByName(const std::string& query) const {
    return searchByName(m_patients, query);
}

std::vector<const Patient*> AppointmentManager::searchPatientsByPhone(const std::string& query) const {
    return searchByPhone(m_patients, query);
}

const Patient* AppointmentManager::findPatientById(int id) const {
    return findById(m_patients, id);
}

const Provider* AppointmentManager::findProviderById(int id) const {
    return findById(m_providers, id);
}

const std::unordered_map<int, Provider>& AppointmentManager::getProviders() const {
    return m_providers;
}

// returns a new sorted list of provider IDs in ascending order
std::vector<int> AppointmentManager::getProviderIDsInOrder() const {
    return getIDsInOrder(m_providers);
}

std::vector<const Provider*> AppointmentManager::searchProvidersByName(const std::string& query) const {
    return searchByName(m_providers, query);
}

std::vector<const Provider*> AppointmentManager::searchProvidersByPhone(const std::string& query) const {
    return searchByPhone(m_providers, query);
}

const std::vector<Appointment>& AppointmentManager::getAppointments() const {
    return m_appointments;
}

void AppointmentManager::loadProvider(const Provider& provider) {
    m_providers.insert_or_assign(provider.getProviderID(), provider);

    if (provider.getProviderID() >= m_nextProviderId) {
        m_nextProviderId = provider.getProviderID() + 1;
    }
}

void AppointmentManager::loadPatient(const Patient& patient) {
    m_patients.insert_or_assign(patient.getPatientID(), patient);

    if (patient.getPatientID() >= m_nextPatientId) {
        m_nextPatientId = patient.getPatientID() + 1;
    }
}

bool AppointmentManager::cancelAppointment(int appointmentID) {
    //Searching for if appointment exists
    for (Appointment& appointment : m_appointments) {
        if (appointment.getAppointmentID() == appointmentID) {
            //Checking if appointment had been cancelled already
            if (appointment.getStatus() != AppointmentStatus::Scheduled) {
                return false;
            }

            //Searches for provider assgined to the appointment
            auto provider = m_providers.find(appointment.getProviderID());

            if (provider == m_providers.end()) {
                //No match found
                return false;
            }

            //Freeing the appointment's time slots
            if (!provider->second.freeSlots(appointment.getDateTime(), 
                    appointment.getDurationMinutes())) {
                return false;
            }

            //Updating the appointment status
            appointment.setStatus(AppointmentStatus::Cancelled);

            //Canceling was successful
            return true;
        }
    }

    //AppointmentID not found
    return false;
}

bool AppointmentManager::cancelWaitlistedAppointment(int appointmentID) {
    //Searching for if appointment exists
    for (Appointment& appointment : m_appointments) {
        if (appointment.getAppointmentID() == appointmentID) {
            //Checking if appointment had been cancelled already
            if (appointment.getStatus() != AppointmentStatus::Waitlisted) {
                return false;
            }

            //Updating the appointment status
            appointment.setStatus(AppointmentStatus::Cancelled);

            //Canceling was successful
            return true;
        }
    }

    //AppointmentID not found
    return false;
}

void AppointmentManager::updateWaitlist(int providerID, DateTime date, Waitlist& waitlist) {
    //Finds provider
    auto provider = m_providers.find(providerID);

    if (provider == m_providers.end()) {
        return;
    }

    //Getting waitlisted appointment with provider
    std::vector<WaitListEntry> requests = waitlist.getMatchRequests(providerID, date);

    //find appointentment that match first come first served
    for (const WaitListEntry& req : requests) {
        auto appointment = std::find_if(m_appointments.begin(),
                                        m_appointments.end(),
                                        [&req](const Appointment& app) {
                                            return app.getAppointmentID() == req.appointmentID;
                                        }
        );

        if (appointment == m_appointments.end()) {
            continue;
        }

        //Checking if appointment is waitlisted
        if (appointment->getStatus() != AppointmentStatus::Waitlisted) {
            continue;
        }

        //Checking if time fits
        int duration = appointment->getDurationMinutes();

        if (!provider->second.isAvailable(appointment->getDateTime(), duration)) {
            //Doesn't fit
            continue;
        }

        //Reserving provider's time slots
        if (!provider->second.bookSlots(appointment->getDateTime(), duration)) {
            continue;
        }

        //Updateing appointment status
        appointment->setStatus(AppointmentStatus::Scheduled);

        //Removing request from waitlist
        waitlist.removeRequest(req.requestID);
    }
}