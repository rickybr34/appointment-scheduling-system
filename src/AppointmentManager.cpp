#include "AppointmentManager.h"
#include "Waitlist.h"
#include <algorithm>

int AppointmentManager::addPatient(const std::string& firstName, const std::string& lastName, const Contact& contact) {
    // input validation before assigning new id
    if (firstName.empty() || lastName.empty()) {
        return -1;
    }
    if (!Contact::isPhoneValid(contact.getPhoneNum())){
        return -1;
    }
    int id = m_nextPatientId++;
    m_patients.insert({id, Patient(id, firstName, lastName, contact)});
    return id;

}

int AppointmentManager::addProvider(const std::string& firstName, const std::string& lastName, const Contact& contact) {
    if (firstName.empty() || lastName.empty() || !Contact::isPhoneValid(contact.getPhoneNum())) {
        return -1;
    }
    int id = m_nextProviderId++;
    m_providers.insert({id, Provider(id, firstName, lastName, contact)});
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