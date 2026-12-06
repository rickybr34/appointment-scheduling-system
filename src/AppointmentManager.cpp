#include "AppointmentManager.h"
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
    if (first.empty() || last.empty()) {
        return -1;
    }
    if (!Contact::isPhoneValid(contact.getPhoneNum())){
        return -1;
    }
    int id = m_nextPatientId++;
    m_patients.insert({id, Patient(id, first, last, contact)});
    return id;

}

int AppointmentManager::addProvider(const std::string& firstName, const std::string& lastName, const Contact& contact) {
    const std::string first = trimWhitespace(firstName);
    const std::string last = trimWhitespace(lastName);
    if (first.empty() || last.empty() || !Contact::isPhoneValid(contact.getPhoneNum())) {
        return -1;
    }
    int id = m_nextProviderId++;
    m_providers.insert({id, Provider(id, first, last, contact)});
    return id;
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

const std::unordered_map<int, Patient>& AppointmentManager::getPatients() const {
    return m_patients;
}

// returns a new sorted list of patient IDs in ascending order
std::vector<int> AppointmentManager::getPatientIDsInOrder() const {
    std::vector<int> ids;
    // patient is [id, Patient]
    for (const auto& patient : m_patients){
        ids.push_back(patient.first);
    }
    std::sort(ids.begin(), ids.end());
    return ids;

}
std::vector<const Patient*> AppointmentManager::searchPatientsByName(const std::string& query) const {
    std::vector<const Patient*> matches;
    const std::string normalizedQuery = toLower(trimWhitespace(query));
    if (normalizedQuery.empty()) {
        return matches;
    }
    for (int id : getPatientIDsInOrder()) {
        const Patient& patient = m_patients.at(id);
        if (nameStartsWith(patient, normalizedQuery)) {
            matches.push_back(&patient);
        }
    }
    return matches;
}

std::vector<const Patient*> AppointmentManager::searchPatientsByPhone(const std::string& query) const {
    std::vector<const Patient*> matches;
    const std::string phone = trimWhitespace(query);
    // the query must use the same XXX-XXX-XXXX format as stored phone numbers
    if (!Contact::isPhoneValid(phone)) {
        return matches;
    }
    for (int id : getPatientIDsInOrder()) {
        const Patient& patient = m_patients.at(id);
        if (patient.getContact().getPhoneNum() == phone) {
            matches.push_back(&patient);
        }
    }
    return matches;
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
    std::vector<int> ids;
    // provider is [id, Provider]
    for (const auto& provider : m_providers) {
        ids.push_back(provider.first);
    }
    std::sort(ids.begin(), ids.end());
    return ids;
}

std::vector<const Provider*> AppointmentManager::searchProvidersByName(const std::string& query) const {
    std::vector<const Provider*> matches;
    const std::string normalizedQuery = toLower(trimWhitespace(query));
    if (normalizedQuery.empty()) {
        return matches;
    }
    for (int id : getProviderIDsInOrder()) {
        const Provider& provider = m_providers.at(id);
        if (nameStartsWith(provider, normalizedQuery)) {
            matches.push_back(&provider);
        }
    }
    return matches;
}

std::vector<const Provider*> AppointmentManager::searchProvidersByPhone(const std::string& query) const {
    std::vector<const Provider*> matches;
    const std::string phone = trimWhitespace(query);
    // the query must use the same XXX-XXX-XXXX format as stored phones
    if (!Contact::isPhoneValid(phone)) {
        return matches;
    }
    for (int id : getProviderIDsInOrder()) {
        const Provider& provider = m_providers.at(id);
        if (provider.getContact().getPhoneNum() == phone) {
            matches.push_back(&provider);
        }
    }
    return matches;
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
