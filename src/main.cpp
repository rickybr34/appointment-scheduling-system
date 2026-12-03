
#include <iostream>
#include <string>
#include "AppointmentManager.h"
#include "DataStorage.h"


// prints a prompt (ex. "First name: "), reads one line of user input and returns it
std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    return line;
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

// print for provider inforamtion
void viewProviders(const AppointmentManager& manager) {
    const std::vector<Provider>& providers = manager.getProviders();

    // setup lastName and ID only
    if (!providers.empty()) {
        for (const Provider& provider : providers) {
            std::cout << "\n------------------------\n";
            std::cout << "~Dr." << provider.getLastName() << std::endl;
            std::cout << "~ID: " << provider.getProviderID()
                      << "\n------------------------\n" << std::endl;
        }
    } else {
        std::cout << "No Providers Registered.\n------------------------\n" << std::endl;
    }
}


int main() {                // HEADER
    std::cout << "\n====================================\n"
                << "       CLINIC APPOINTMENT SYSTEM\n"
                << "====================================\n" << std::endl;
    
    AppointmentManager manager;

    // Load previously saved providers when the program starts
    DataStorage::loadProviders(manager);

    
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
                << "8. View Waitlists\n\n"

                << "0. Exit\n\n"
                << "====================================" << std::endl;

        std::string choice = readLine("~Pick your selection: ");

        if (choice == "1") {
            std::string firstName = readLine("\n------------------------\n~First name: ");
            while (firstName.empty()) {
                std::cout << "~First name is required. Try again.\n";
                firstName = readLine("~First name: ");
            }
            std::string lastName = readLine("~Last name: ");
            while (lastName.empty()) {
                std::cout << "~Last name is required. Try again.\n";
                lastName = readLine("Last name: ");
            }
            std::string phone = readLine("~Phone: ");
            while (!Contact::isPhoneValid(phone)) {
                std::cout << "~Phone must have 10 digits. Enter in the format XXX-XXX-XXXX. Try again.\n";
                phone = readLine("~Phone: ");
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

        // Setup for provider 
        } else if (choice == "3") {
            std::string firstName = readLine("\n------------------------\n~First name: ");
            while (firstName.empty()) {
                std::cout << "~First name is required. Try again.\n";
                firstName = readLine("~First name: ");
            }

            std::string lastName = readLine("~Last name: ");
            while (lastName.empty()) {
                std::cout << "~Last name is required. Try again.\n";
                lastName = readLine("~Last name: ");
            }

            // register the new provider --> print full name 
            int id = manager.addProvider(firstName, lastName);

            // during -1 check, if the provider registration failed, print an error message, otherwise print the new provider's name and id
            if (id == -1) {
                std::cout << "Provider registration failed.\n";
            } else {
                // Save the updated provider list to the CSV file
                DataStorage::saveProviders(manager);

                std::cout << "\nNew provider " << firstName << " " << lastName
                        << " registered with ID: " << id << "\n------------------------\n\n";
            }

        // Setup for provider view
        } else if (choice == "4") {
            std::cout << "\nProviders:" << std::endl;
            viewProviders(manager);

        // exist the program
        } else if (choice == "0") {
                break;
        } else { // additional condition, for reattempting the menu if the user input is invalid
            std::cout << "Invalid selection. Please try again.\n------------------------\n"; 
        }
    }
    return 0;
}
