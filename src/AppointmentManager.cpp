#include "AppointmentManager.h"
#include <algorithm>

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

int AppointmentManager::addProvider(const std::string& firstName, const std::string& lastName, const Contact& contact,
                                    const std::string& speciality) {
    const std::string first = trimWhitespace(firstName);
    const std::string last = trimWhitespace(lastName);
    const std::string trimmedSpeciality = trimWhitespace(speciality);
    if (first.empty() || last.empty() || trimmedSpeciality.empty() ||
        !Contact::isPhoneValid(contact.getPhoneNum())) {
        return -1;
    }
    int id = m_nextProviderId++;
    m_providers.insert({id, Provider(id, first, last, contact, trimmedSpeciality)});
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
const std::unordered_map<int, Provider>& AppointmentManager::getProviders() const {
    return m_providers;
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
