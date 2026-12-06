#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include "AppointmentManager.h"
#include "DataStorage.h"


// prints a prompt (ex. "First name: "), reads one line of user input and returns it
std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    return line;
}

// returns text as a whole number, or -1 if it is not a number
int parseInt(const std::string& text) {
    try {
        std::size_t charactersRead = 0; 
        int value = std::stoi(text, &charactersRead);
        if (charactersRead != text.size()) {
            return -1;
        }
        return value;
    } catch (const std::exception&) {
        return -1;  // not a usable number
    }
}

// reads a whole number from the user; returns -1 if the input is not a number
int readInt(const std::string& prompt) {
    return parseInt(readLine(prompt));
}

// lowest option number accepted by readUserSelection
const int LOWEST_SELECTION = 1;

// asks until the user enters a number from LOWEST_SELECTION to maxSelection
int readUserSelection(const std::string& prompt, int maxSelection) {
    int numPicked = readInt(prompt);
    while (numPicked < LOWEST_SELECTION || numPicked > maxSelection) {
        std::cout << "Invalid selection. Try again.\n";
        numPicked = readInt(prompt);
    }
    return numPicked;
}

// returns the word for a search method: 1 = name, 2 = phone, 3 = ID
std::string getSearchMethodName(int searchMethod) {
    if (searchMethod == 1) {
        return "name";
    }
    if (searchMethod == 2) {
        return "phone";
    }
    return "ID";
}   

// returns a message explaining why query can't be searched if they enter invalid input or "" if its valid and can be searched
std::string getSearchInputError(int searchMethod, const std::string& query) {
    const std::string trimmedQuery = AppointmentManager::trimWhitespace(query);
    if (trimmedQuery.empty()) {
        return "Please enter something to search for.";
    }
    if (searchMethod == 2 && !Contact::isPhoneValid(trimmedQuery)) {
        return "Phone must be in the format XXX-XXX-XXXX.";
    }
    // IDs start at 1, and parseInt returns -1 for anything that isn't a number
    if (searchMethod == 3 && parseInt(trimmedQuery) < 1) {
        return "ID must be a positive whole number.";
    }
    return "";
}

// line printed before and after the search screens
const std::string SEARCH_DIVIDER = "------------------------";

// prints one search result in format ID | full name | phone
void printPerson(int personID, const Person& person) {
    std::cout << "  ID: " << personID
              << " | " << person.getFullName()
              << " | " << person.getContact().getPhoneNum() << "\n";
}

// prints the patients matching query; returns false if there are none
bool showPatientMatches(const AppointmentManager& manager, int searchMethod, const std::string& query) {
    std::vector<const Patient*> matches;
    if (searchMethod == 1) {
        matches = manager.searchPatientsByName(query);
    } else if (searchMethod == 2) {
        matches = manager.searchPatientsByPhone(query);
    } else {
        const int patientID = parseInt(AppointmentManager::trimWhitespace(query));
        const Patient* foundPatient = manager.findPatientById(patientID);
        if (foundPatient != nullptr) {
            matches.push_back(foundPatient);
        }
    }

    if (!matches.empty()) {
        std::cout << "\nFound " << matches.size() << " patient(s):\n";
    }
    for (const Patient* patient : matches) {
        printPerson(patient->getPatientID(), *patient);
    }
    return !matches.empty();
}

// prints the providers matching query; returns false if there are none
bool showProviderMatches(const AppointmentManager& manager, int searchMethod, const std::string& query) {
    std::vector<const Provider*> matches;
    if (searchMethod == 1) {
        matches = manager.searchProvidersByName(query);
    } else if (searchMethod == 2) {
        matches = manager.searchProvidersByPhone(query);
    } else {
        const int providerID = parseInt(AppointmentManager::trimWhitespace(query));
        const Provider* foundProvider = manager.findProviderById(providerID);
        if (foundProvider != nullptr) {
            matches.push_back(foundProvider);
        }
    }

    if (!matches.empty()) {
        std::cout << "\nFound " << matches.size() << " provider(s):\n";
    }
    for (const Provider* provider : matches) {
        printPerson(provider->getProviderID(), *provider);
    }
    return !matches.empty();
}

// asks what to search for, shows the matches and offers other options if there are none
void searchMenu(const AppointmentManager& manager) {
    std::cout << "\n" << SEARCH_DIVIDER << "\n";
    const int personType = readUserSelection("Search for:\n1. Patient\n2. Provider\n~Pick: ", 2);
    int searchMethod = readUserSelection("\nSearch by:\n1. Name\n2. Phone\n3. ID\n~Pick: ", 3);

    while (true) {
        std::string prompt;
        if (searchMethod == 1) {
            prompt = "\n~Enter name: ";
        } else if (searchMethod == 2) {
            prompt = "\n~Enter phone (XXX-XXX-XXXX): ";
        } else {
            prompt = "\n~Enter ID: ";
        }
        const std::string query = readLine(prompt);

        // explain bad input and ask again, instead of saying no one was found
        const std::string inputError = getSearchInputError(searchMethod, query);
        if (!inputError.empty()) {
            std::cout << inputError << "\n";
            continue;
        }

        bool foundMatches = false;
        if (personType == 1) {
            foundMatches = showPatientMatches(manager, searchMethod, query);
        } else {
            foundMatches = showProviderMatches(manager, searchMethod, query);
        }
        if (foundMatches) {
            std::cout << SEARCH_DIVIDER << "\n\n";
            return;
        }

        // the two methods not just used
        int firstAlternativeMethod = 1;
        int secondAlternativeMethod = 2;
        if (searchMethod == 1) {
            firstAlternativeMethod = 2;   // name was used, so offer phone and ID
            secondAlternativeMethod = 3;
        } else if (searchMethod == 2) {
            firstAlternativeMethod = 1;   // phone was used, so offer name and ID
            secondAlternativeMethod = 3;
        } else {
            firstAlternativeMethod = 1;   // ID was used, so offer name and phone
            secondAlternativeMethod = 2;
        }

        std::string people = "providers";
        if (personType == 1) {
            people = "patients";
        }
        std::cout << "\nNo " << people << " found for \"" << query << "\".\n"
                  << "1. Try again\n"
                  << "2. Search by " << getSearchMethodName(firstAlternativeMethod) << "\n"
                  << "3. Search by " << getSearchMethodName(secondAlternativeMethod) << "\n"
                  << "4. Back to main menu\n";
        const int notFoundSelection = readUserSelection("~Pick: ", 4);

        if (notFoundSelection == 4) {
            std::cout << SEARCH_DIVIDER << "\n\n";
            return;
        }
        if (notFoundSelection == 2) {
            searchMethod = firstAlternativeMethod;
        } else if (notFoundSelection == 3) {
            searchMethod = secondAlternativeMethod;
        }
        // 1 keeps the same method, and the loop asks again
    }
}

// sample providers so staff have someone to book with
void addDemoProviders(AppointmentManager& manager) {
    int lee = manager.addProvider("Dana", "Lee", Contact("617-555-0101", "1 Clinic Way", "dlee@clinic.com"));
    manager.addAvailability(lee, DateTime{2026, 11, 18, 9, 0}, DateTime{2026, 11, 18, 12, 0});
    manager.addAvailability(lee, DateTime{2026, 11, 19, 9, 0}, DateTime{2026, 11, 19, 12, 0});

    int patel = manager.addProvider("Raj", "Patel", Contact("617-555-0102", "1 Clinic Way", "rpatel@clinic.com"));
    manager.addAvailability(patel, DateTime{2026, 11, 18, 13, 0}, DateTime{2026, 11, 18, 16, 0});
    manager.addAvailability(patel, DateTime{2026, 11, 20, 9, 0}, DateTime{2026, 11, 20, 12, 0});
}

// walks staff through picking a patient, provider, type and time, then books the appointment
void scheduleAppointment(AppointmentManager& manager) {
    if (manager.getPatients().empty()) {
        std::cout << "No patients registered yet. Add a patient first.\n\n";
        return;
    }

    std::cout << "\nPatients:\n";
    for (int id : manager.getPatientIDsInOrder()) {
        std::cout << "  " << id << ") " << manager.getPatients().at(id).getFullName() << "\n";
    }
    int patientID = readInt("Patient ID: ");
    while (manager.getPatients().count(patientID) == 0) {
        std::cout << "Unknown patient ID. Try again.\n";
        patientID = readInt("Patient ID: ");
    }

    std::vector<int> providerIds;
    for (const auto& entry : manager.getProviders()) {
        providerIds.push_back(entry.first);
    }
    std::sort(providerIds.begin(), providerIds.end());
    std::cout << "\nProviders:\n";
    for (int id : providerIds) {
        const Provider& provider = manager.getProviders().at(id);
        std::cout << "  " << id << ") " << provider.getFullName() << "\n";
    }
    int providerID = readInt("Provider ID: ");
    while (manager.getProviders().count(providerID) == 0) {
        std::cout << "Unknown provider ID. Try again.\n";
        providerID = readInt("Provider ID: ");
    }

    const std::vector<AppointmentType> types = {
        AppointmentType::FollowUp, AppointmentType::Checkup, AppointmentType::NewPatient
    };
    std::cout << "\nAppointment types:\n";
    for (size_t i = 0; i < types.size(); i++) {
        std::cout << "  " << i + 1 << ") " << toString(types[i]) << " (" << getDurationMinutes(types[i]) << " min)\n";
    }
    int typeChoice = readInt("Type: ");
    while (typeChoice < 1 || typeChoice > static_cast<int>(types.size())) {
        std::cout << "Choose a listed type. Try again.\n";
        typeChoice = readInt("Type: ");
    }
    AppointmentType type = types[typeChoice - 1];

    std::vector<DateTime> times = manager.getAvailableTimes(providerID, type);
    if (times.empty()) {
        std::cout << "No available times for this provider and appointment type.\n\n";
        return;
    }
    std::cout << "\nAvailable times:\n";
    for (size_t i = 0; i < times.size(); i++) {
        std::cout << "  " << i + 1 << ") " << times[i].toString() << "\n";
    }
    int timeChoice = readInt("Time: ");
    while (timeChoice < 1 || timeChoice > static_cast<int>(times.size())) {
        std::cout << "Choose a listed time. Try again.\n";
        timeChoice = readInt("Time: ");
    }
    DateTime start = times[timeChoice - 1];

    int appointmentID = manager.bookAppt(patientID, providerID, start, type);
    if (appointmentID == -1) {
        std::cout << "Error: Appointment could not be scheduled. The time is not available.\n\n";
        return;
    }
    std::cout << "\nAppointment " << appointmentID << " scheduled:\n"
              << "  Patient:  " << manager.getPatients().at(patientID).getFullName() << "\n"
              << "  Provider: " << manager.getProviders().at(providerID).getFullName() << "\n"
              << "  Time:     " << start.toString() << "\n"
              << "  Type:     " << toString(type) << " (" << getDurationMinutes(type) << " min)\n\n";
}

// prints every registered patient in sorted id order
void viewPatients(const AppointmentManager& manager){
    const std::unordered_map<int, Patient>& patientsRegistered = manager.getPatients();
    if(!patientsRegistered.empty()){
        for (int id : manager.getPatientIDsInOrder()){
            const Patient& patient = patientsRegistered.at(id);
            std::cout << "\n------------------------\n~Name:   " << patient.getFullName() << std::endl;
            std::cout << "~ID:   " << id << std::endl;
            const Contact& contact = patient.getContact();
            std::cout << "~Email:   " << contact.getEmail() << std::endl;
            std::cout << "~Phone:   " << contact.getPhoneNum() << std::endl;
            std::cout << "~Address: " << contact.getAddress() + "\n------------------------\n" << std::endl;

        }
    } else {
        std::cout << "No Patients Registered.\n------------------------\n" << std::endl;
    }

}

// prints every registered provider in sorted id order
void viewProviders(const AppointmentManager& manager){
    const std::unordered_map<int, Provider>& providersRegistered = manager.getProviders();

    if(!providersRegistered.empty()){
        // Display providers in order by ID
        std::vector<int> providerIDs;
        for (const auto& entry : providersRegistered){
            providerIDs.push_back(entry.first);
        }
        std::sort(providerIDs.begin(), providerIDs.end());

        for (int id : providerIDs){
            const Provider& provider = providersRegistered.at(id);
            std::cout << "\n------------------------\n";
            std::cout << "~Dr. " << provider.getFullName() << std::endl;
            std::cout << "~ID: " << id << std::endl;
        }
        std::cout << "------------------------\n" << std::endl;
    } else {
        std::cout << "No Providers Registered.\n------------------------\n" << std::endl;
    }
}

int main() {
    std::cout << "\n====================================\n"
              << "       CLINIC APPOINTMENT SYSTEM\n"
              << "====================================\n" << std::endl;

    AppointmentManager manager;


    // Load previously saved providers when the program starts
    DataStorage::loadProviders(manager);

    // checks if providers is empty before loading demo providers
    if (manager.getProviders().empty()) {
        addDemoProviders(manager);
    }
    
    
    // Demo menu to add patients or exit
    while (true){
        // Remodel this menu to add more functionality as needed
        std::cout << "1. Register Patient\n"
                << "2. View Patients\n\n"

                << "3. Register Provider\n"
                << "4. View Providers\n"
                << "5. Manage Provider Availability\n\n"

                << "6. Schedule Appointment\n"
                << "7. View Appointments\n"
                << "8. View Waitlists\n"
                << "9. Search\n\n"

                << "0. Exit\n\n"
                << "====================================" << std::endl;

        std::string choice = readLine("~Pick your selection: ");

        if (choice == "1") {
            std::string firstName = AppointmentManager::trimWhitespace(readLine("\n------------------------\n~First name: "));
            while (firstName.empty()) {
                std::cout << "~First name is required. Try again.\n";
                firstName = AppointmentManager::trimWhitespace(readLine("~First name: "));
            }
            std::string lastName = AppointmentManager::trimWhitespace(readLine("~Last name: "));
            while (lastName.empty()) {
                std::cout << "~Last name is required. Try again.\n";
                lastName = AppointmentManager::trimWhitespace(readLine("~Last name: "));
            }
            std::string phone = AppointmentManager::trimWhitespace(readLine("~Phone: "));
            while (!Contact::isPhoneValid(phone)) {
                std::cout << "~Phone must have 10 digits. Enter in the format XXX-XXX-XXXX. Try again.\n";
                phone = AppointmentManager::trimWhitespace(readLine("~Phone: "));
            }
            std::string email = readLine("~Email: ");
            std::string address = readLine("~Address: " );

            int id = manager.addPatient(firstName, lastName, Contact(phone, address, email));
            if (id == -1) {
                std::cout << "Error: Patient failed to be registered. Make sure all fields are input correctly.\n";
            } else {
                std::cout << "\nNew patient " << firstName << " " << lastName << " registered with ID: " << id << "\n------------------------\n\n";
            }
        } else if (choice == "2") {
            std::cout << "\nPatients:" << std::endl;
            viewPatients(manager);

        // addtional setup for provider view 
        } else if (choice == "4") {
            std::cout << "\nProviders:" << std::endl;
            viewProviders(manager);

        // Setup for provider
        } else if (choice == "3") {
            std::string firstName = AppointmentManager::trimWhitespace(readLine("\n------------------------\n~First name: "));
            while (firstName.empty()) {
                std::cout << "~First name is required. Try again.\n";
                firstName = AppointmentManager::trimWhitespace(readLine("~First name: "));
            }

            std::string lastName = AppointmentManager::trimWhitespace(readLine("~Last name: "));
            while (lastName.empty()) {
                std::cout << "~Last name is required. Try again.\n";
                lastName = AppointmentManager::trimWhitespace(readLine("~Last name: "));
            }

            std::string phone = AppointmentManager::trimWhitespace(readLine("~Phone: "));
            while (!Contact::isPhoneValid(phone)) {
                std::cout << "~Phone must have 10 digits in the format XXX-XXX-XXXX. Try again.\n";
                phone = AppointmentManager::trimWhitespace(readLine("~Phone: "));
            }

            int id = manager.addProvider(firstName, lastName, Contact(phone, "", ""));

            // during -1 check, if the provider registration failed, print an error message, otherwise print the new provider's name and id
            if (id == -1) {
                std::cout << "Provider registration failed.\n";
            } else {
                // Save the updated provider list to the CSV file
                DataStorage::saveProviders(manager);

                std::cout << "\nNew provider " << firstName << " " << lastName
                        << " registered with ID: " << id << "\n------------------------\n\n";
            }

        } else if (choice == "6") {
            scheduleAppointment(manager);
        } else if (choice == "9") {
            searchMenu(manager);
        } else if (choice == "0") {
                break;
        } else { // additional condition, for reattempting the menu if the user input is invalid
            std::cout << "Invalid selection. Please try again.\n------------------------\n";
        }
    }
    return 0;
}
