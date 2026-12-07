#include <algorithm>
#include <ctime>
#include <iostream>
#include <set>
#include <sstream>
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

// reads a whole number from the user; returns -1 if the input is not a number
int readInt(const std::string& prompt) {
    std::string line = readLine(prompt);
    try {
        size_t used = 0;
        int value = std::stoi(line, &used);
        return used == line.size() ? value : -1;
    } catch (const std::exception&) {
        return -1;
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

    // display providers in order by ID
    std::vector<int> providerIds;
    for (const auto& entry : manager.getProviders()) {
        providerIds.push_back(entry.first);
    }
    // sort provider IDs to display them in order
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

    // define the available appointment types
    const std::vector<AppointmentType> types = {
        AppointmentType::FollowUp, AppointmentType::Checkup, AppointmentType::NewPatient
    };

    // display appointment types and prompt for selection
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

    // get available times for the provider and type
    std::vector<DateTime> times = manager.getAvailableTimes(providerID, type);
    if (times.empty()) {
        std::cout << "No available times for this provider and appointment type.\n\n";
        return;
    }

    // display available times and prompt for selection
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
// lets staff set a provider's availability for the next four weeks
void manageProviderAvailability(AppointmentManager& manager) {
    if (manager.getProviders().empty()) {
        std::cout << "No providers registered yet. Add a provider first.\n\n";
        return;
    }

    // Display providers in order by ID
    std::vector<int> providerIDs;
    for (const auto& entry : manager.getProviders()) {
        providerIDs.push_back(entry.first);
    }
    std::sort(providerIDs.begin(), providerIDs.end());

    std::cout << "\nProviders:\n";
    for (int id : providerIDs) {
        const Provider& provider = manager.getProviders().at(id);
        std::cout << "  " << id << ") " << provider.getFullName() << "\n";
    }

    // Prompt for provider ID and validate
    int providerID = readInt("Provider ID: ");
    while (manager.getProviders().count(providerID) == 0) {
        std::cout << "Unknown provider ID. Try again.\n";
        providerID = readInt("Provider ID: ");
    }

    // Let staff select the provider's working days
    std::cout << "\nSelect the provider's working days:\n"
              << "1. Monday\n"
              << "2. Tuesday\n"
              << "3. Wednesday\n"
              << "4. Thursday\n"
              << "5. Friday\n";
    // prompt asking for days in format (#,#), example 1,3,5
    std::string dayInput = readLine("~Select days in format (#,#):\n");

    // Use a set to store unique working days
    std::set<int> workingDays;
    std::stringstream dayStream(dayInput);
    std::string dayToken;
    bool validDays = true;

    // Read and validate each selected weekday
    while (std::getline(dayStream, dayToken, ',')) {
        try {
            // Use a stringstream to parse the day number and check for extra characters
            std::stringstream tokenStream(dayToken);
            int dayNumber;
            char extra;

            // setup tryna keep only numbers 1-5, if not valid, set validDays to false and break
            if (!(tokenStream >> dayNumber) || (tokenStream >> extra) ||
                dayNumber < 1 || dayNumber > 5) {
                validDays = false;
                break;
            }

            workingDays.insert(dayNumber);
        } catch (const std::exception&) {
            validDays = false;
            break;
        }
    }

    if (!validDays || workingDays.empty()) {
        std::cout << "Invalid day selection. Please use the format 1,3,5.\n\n";
        return;
    }

    // Find the date of next Monday
    std::time_t now = std::time(nullptr);
    std::tm* currentDate = std::localtime(&now);

    // for debugging purposes, print the current date
    if (currentDate == nullptr) {
        std::cout << "Unable to get the current date.\n\n";
        return;
    }

    int daysUntilMonday = (8 - currentDate->tm_wday) % 7;

    // If today is Monday, start with the following Monday
    if (daysUntilMonday == 0) {
        daysUntilMonday = 7;
    }
    
    // Create a DateTime object for the next Monday at 00:00
    DateTime nextMonday{
        currentDate->tm_year + 1900,
        currentDate->tm_mon + 1,
        currentDate->tm_mday,
        0,
        0
    };

    // Add the days until next Monday to the current date
    nextMonday = nextMonday.plusMinutes(daysUntilMonday * 24 * 60);

    // Create availability for the next four weeks
    int daysAdded = 0;
    std::vector<std::string> scheduledDates;

    for (int i = 0; i < 28; i++) {
        DateTime date = nextMonday.plusMinutes(i * 24 * 60);

        // Monday = 1, Tuesday = 2, through Friday = 5
        int weekday = (i % 7) + 1;

        if (workingDays.count(weekday) > 0) {
            // Morning availability: 9 AM - 12 PM
            DateTime morningStart{date.year, date.month, date.day, 9, 0};
            DateTime morningEnd{date.year, date.month, date.day, 12, 0};

            // Afternoon availability: 1 PM - 5 PM
            DateTime afternoonStart{date.year, date.month, date.day, 13, 0};
            DateTime afternoonEnd{date.year, date.month, date.day, 17, 0};

            // Add availability for both morning and afternoon
            bool morningAdded = manager.addAvailability(
                providerID, morningStart, morningEnd
            );
            bool afternoonAdded = manager.addAvailability(
                providerID, afternoonStart, afternoonEnd
            );

            if (!morningAdded || !afternoonAdded) {
                std::cout << "Unable to add provider availability.\n\n";
                return;
            }

            daysAdded++;    // Increment the count of days added

            // setup months array to convert month number to month name
            const std::string months[] = {
                "January", "February", "March", "April",
                "May", "June", "July", "August",
                "September", "October", "November", "December"
            };

            // Store the scheduled date in a readable format
            scheduledDates.push_back(
                months[date.month - 1] + " " +
                std::to_string(date.day) + ", " +
                std::to_string(date.year)
            );
        }
    }

    // Overall print the provider's availability summary
    std::cout << "\nProvider availability added successfully!\n"
            << "------------------------\n"
            << "Provider: " << manager.getProviders().at(providerID).getFullName() << "\n"
            << "Working days: " << daysAdded << " days over 4 weeks\n"
            << "Hours: 9:00 AM - 12:00 PM and 1:00 PM - 5:00 PM\n"
            << "Schedule:\n";

    for (const std::string& date : scheduledDates) {
        std::cout << " -" << date << "\n";
    }
    std::cout << "------------------------\n\n"; // closing line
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

            std::string phone = readLine("~Phone: ");
            while (!Contact::isPhoneValid(phone)) {
                std::cout << "~Phone must have 10 digits in the format XXX-XXX-XXXX. Try again.\n";
                phone = readLine("~Phone: ");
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

        } else if (choice == "5") {
            manageProviderAvailability(manager);
        } else if (choice == "6") {
            scheduleAppointment(manager);
        } else if (choice == "0") {
                break;
        } else { // additional condition, for reattempting the menu if the user input is invalid
            std::cout << "Invalid selection. Please try again.\n------------------------\n";
        }
    }
    return 0;
}
