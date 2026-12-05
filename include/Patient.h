#ifndef PATIENT_H
#define PATIENT_H

#include <string>
#include "Person.h"

// A patient registered with the clinic
class Patient : public Person {
public:
    Patient(int patientID, const std::string& firstName, const std::string& lastName, const Contact& contact);

    int getPatientID() const;
    
    private:
    int m_patientID;
};

#endif