#ifndef APPOINTMENT_MANAGER_H
#define APPOINTMENT_MANAGER_H

#include <string>
#include <unordered_map>
#include <vector>
#include "Appointment.h"
#include "Patient.h"
#include "Provider.h"

class Waitlist;

class AppointmentManager {
public:
    // Registers a new patient and assigns them a unique numerical id
    // returns -1 if a name is blank or phone is not valid, otherwise returns new id
    // outer whitespace is removed from the names and phone before they are checked and stored
    int addPatient(const std::string& firstName, const std::string& lastName, const Contact& contact);

    // REmoves a patient by id along with their appointments, returns false if the patient does not exist
    bool removePatient(int patientID);

    // Registers a new provider; returns -1 if a name is blank or the phone is invalid, otherwise returns new id
    // outer whitespace is removed from the names and phone before they are checked and stored
    int addProvider(const std::string& firstName, const std::string& lastName, const Contact& contact);

    // Removes a provider by ID; returns false if the provider has appointments
    bool removeProvider(int providerID);

    // Adds a slot every SLOT_MINUTES from start up to (not including) end, on the same day or at the following midnight
    // returns false if the provider is unknown or the range is invalid
    bool addAvailability(int providerID, const DateTime& start, const DateTime& end);

    // Start times where the provider can fit an appointment of the given type
    std::vector<DateTime> getAvailableTimes(int providerID, AppointmentType type) const;

    //Gets provider's times available or not
    std::vector<DateTime> getProviderWorkingTimes(int providerID, const DateTime& date, AppointmentType type) const;

    // Books an appointment and closes the provider's slots it covers
    // returns -1 if the patient or provider is unknown or the time is not fully available, otherwise returns new id
    int bookAppt(int patientID, int providerID, const DateTime& start, AppointmentType type);

    //Adds an appointment to the waitlist
    int addApptWaitlist(int patientID, int providerID, const DateTime& start, AppointmentType type);

    const std::unordered_map<int, Patient>& getPatients() const;

    std::vector<int> getPatientIDsInOrder() const;

    // patients whose first, last, or full name starts with query (ignores case and outer whitespace), sorted by ID
    // a blank query matches no one
    std::vector<const Patient*> searchPatientsByName(const std::string& query) const;

    // patients whose phone equals query (XXX-XXX-XXXX, outer whitespace ignored), sorted by ID
    // returns nothing if query is not a valid phone number
    std::vector<const Patient*> searchPatientsByPhone(const std::string& query) const;

    const std::unordered_map<int, Provider>& getProviders() const;

    std::vector<int> getProviderIDsInOrder() const;

    // same rules as searchPatientsByName, applied to providers
    std::vector<const Provider*> searchProvidersByName(const std::string& query) const;

    // same rules as searchPatientsByPhone, applied to providers
    std::vector<const Provider*> searchProvidersByPhone(const std::string& query) const;
    
    // returns the patient with this ID, or nullptr if there is none
    const Patient* findPatientById(int id) const;
    
    // returns the provider with this ID, or nullptr if there is none
    const Provider* findProviderById(int id) const;
    
    const std::vector<Appointment>& getAppointments() const;

    // this adds a provide that was loaded from saved data only
    void loadProvider(const Provider& provider);

    // this adds a patieng that was loaded from saved data only
    void loadPatient(const Patient& patient);

    //Cancels appointments
    bool cancelAppointment(int appointmentID);

    //Cancels waitlisted appointments
    bool cancelWaitlistedAppointment(int appointmentID);

    //Updates waitlist after cancelation
    void updateWaitlist(int providerID, DateTime date, Waitlist& waitlist);
    // returns a copy of text without leading and trailing whitespace
    static std::string trimWhitespace(const std::string& text);

private:
    std::unordered_map<int, Patient> m_patients;
    int m_nextPatientId = 1;
    std::unordered_map<int, Provider> m_providers;
    int m_nextProviderId = 1;
    std::vector<Appointment> m_appointments;
    int m_nextAppointmentId = 1;
};

#endif