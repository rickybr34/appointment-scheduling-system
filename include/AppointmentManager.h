#ifndef APPOINTMENT_MANAGER_H
#define APPOINTMENT_MANAGER_H

#include <string>
#include <unordered_map>
#include <vector>
#include "Patient.h"
#include "Provider.h"

class AppointmentManager {
public:
    // Registers a new patient and assigns them a unique numerical id
    // returns -1 if a name is empty or phone is not valid, otherwise returns new id
    int addPatient(const std::string& firstName, const std::string& lastName, const Contact& contact);

    // Returns all registered patients in read only view
    const std::unordered_map<int, Patient>& getPatients() const;

    // returns all registered providers
    const std::vector<Provider>& getProviders() const;

    // returns a new sorted list of patient IDs in ascending order
    std::vector<int> getPatientIDsInOrder() const;

    // Provider functions, returns the new provider id if successful, otherwise returns -1
    int addProvider(const std::string& firstName, const std::string& lastName);

    // this adds a provide that was loaded from saved data only
    void loadProvider(const Provider& provider);

private:
    std::unordered_map<int, Patient> m_patients;
    int m_nextPatientId = 1;

    std::vector<Provider> m_providers;      // store all registerd providers
};

#endif