
#include "DataStorage.h"

#include <fstream>
#include <sstream>
#include <string>

// The goal is to save all providers to the CSV file
void DataStorage::saveProviders(const AppointmentManager& manager) {
    std::ofstream file("data/providers.csv");

    if (!file.is_open()) {
        return;
    }

    // as the header row, I will setup as "providerID,firstName,lastName,phone"
    file << "providerID,firstName,lastName,phone\n";

    for (const auto& [id, provider] : manager.getProviders()) {
        file << id << ","
             << provider.getFirstName() << ","
             << provider.getLastName() << ","
             << provider.getContact().getPhoneNum() << "\n";
    }
    file.close();
}

// Loads providers from the CSV file
void DataStorage::loadProviders(AppointmentManager& manager) {
    std::ifstream file("data/providers.csv");

    if (!file.is_open()) {
        return;
    }

    std::string line;

    // Skip the header row
    std::getline(file, line);

    while (std::getline(file, line)) {
        std::stringstream ss(line);

        std::string idText;
        std::string firstName;
        std::string lastName;
        std::string phone;

        std::getline(ss, idText, ',');
        std::getline(ss, firstName, ',');
        std::getline(ss, lastName, ',');
        std::getline(ss, phone, ',');

        try {
            int providerID = std::stoi(idText);

            Provider provider(
                providerID,
                firstName,
                lastName,
                Contact(phone, "", "")
            );
            manager.loadProvider(provider);
        }
        catch (const std::exception&) {
            // Skip rows with invalid provider IDs
        }
    }
    file.close();
}


// save all patients to the CSV file
void DataStorage::savePatients(const AppointmentManager& manager) {
    std::ofstream file("data/patients.csv");

    if (!file.is_open()) {
        return;
    }

    // the header row
    file << "PatientID,FirstName,LastName,PhoneNumber,Email,Address\n";

    for (const auto& [id, patient] : manager.getPatients()) {
        file << id << ","
             << patient.getFirstName() << ","
             << patient.getLastName() << ","
             << patient.getContact().getPhoneNum() << ","
             << patient.getContact().getEmail() << ","
             << patient.getContact().getAddress() << "\n";
    }
}

// Loads patients from the CSV file
void DataStorage::loadPatients(AppointmentManager& manager) {
    std::ifstream file("data/patients.csv");

    if (!file.is_open()) {
        return;
    }

    std::string line;

    // Skip the header row
    std::getline(file, line);

    while (std::getline(file, line)) {
        std::stringstream ss(line);

        std::string idText;
        std::string firstName;
        std::string lastName;
        std::string phoneNum;
        std::string email;
        std::string address;

        std::getline(ss, idText, ',');
        std::getline(ss, firstName, ',');
        std::getline(ss, lastName, ',');
        std::getline(ss, phoneNum, ',');
        std::getline(ss, email, ',');
        std::getline(ss, address, ',');

        try {
            int patientID = std::stoi(idText);

            Patient patient(
                patientID,
                firstName,
                lastName,
                Contact(phoneNum, address, email)
            );
            manager.loadPatient(patient);
        }
        catch (const std::exception&) {
            // Skip rows with invalid patient IDs
        }
    }
}
