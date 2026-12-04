#include "Patient.h"

Patient::Patient(int patientID, const std::string& firstName, const std::string& lastName, const Contact& contact)
    : Person(firstName, lastName, contact), m_patientID(patientID) {}

int Patient::getPatientID() const {
    return m_patientID;
}
