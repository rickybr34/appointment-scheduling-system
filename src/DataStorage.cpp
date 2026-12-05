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

    // as the header row, I will setup as "providerID,firstName,lastName"
    file << "providerID,firstName,lastName\n";

    for (const auto& [id, provider] : manager.getProviders()) {
    file << id << ","
         << provider.getFirstName() << ","
         << provider.getLastName() << "\n";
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

        std::getline(ss, idText, ',');
        std::getline(ss, firstName, ',');
        std::getline(ss, lastName, ',');

        try {
    int providerID = std::stoi(idText);

    Provider provider(
        providerID,
        firstName,
        lastName,
        Contact("", "", ""),
        "Primary Care"
    );
    manager.loadProvider(provider);
}
catch (const std::exception&) {
    // Skip rows with invalid provider IDs
            }
        }
    file.close();
}
