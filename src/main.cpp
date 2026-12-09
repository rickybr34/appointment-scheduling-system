#include <algorithm>
#include <ctime>
#include <iostream>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include <algorithm>
#include "AppointmentManager.h"
#include "DataStorage.h"
#include "Waitlist.h"


// prints a prompt (ex. "First name: "), reads one line of user input and returns it
std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    return line;
}

// prints a header for each feature
void printHeader(const std::string& title) {
    std::cout << "\n====================================\n"
              << "       " << title << "\n"
              << "====================================\n";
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
void printPerson(int personID, const Person& person, const std::string& idLabel) {
    std::cout << "  " << idLabel << ": " << personID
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
        printPerson(patient->getPatientID(), *patient, "Patient ID");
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
        printPerson(provider->getProviderID(), *provider, "Provider NPI");
    }
    return !matches.empty();
}

// asks what to search for, shows the matches and offers other options if there are none
void searchMenu(const AppointmentManager& manager) {
    printHeader("9. Search Patients / Providers");
    std::cout << "\nSearch for:\n1. Patient\n2. Provider\n";
    const int personType = readUserSelection("~Select what you want to search: ", 2);
    std::cout << "\nSearch Method:\n1. Name\n2. Phone Number\n3. Patient ID / Provider NPI\n";
    int searchMethod = readUserSelection("~Select a search method: ", 3);

    while (true) {
        std::string prompt;
        if (searchMethod == 1) {
            prompt = "\n~Enter name: ";
        } else if (searchMethod == 2) {
            prompt = "\n~Enter phone number (XXX-XXX-XXXX): ";
        } else {
            prompt = "\n~Enter Patient ID / Provider NPI: ";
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
        const int notFoundSelection = readUserSelection("~Select an option: ", 4);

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
void scheduleAppointment(AppointmentManager& manager, Waitlist& waitlist) {
    printHeader("6. Schedule Appointment");
    if (manager.getPatients().empty()) {
        std::cout << "No patients registered yet. Add a patient first.\n\n";
        return;
    }

    std::cout << "\nChoose Patient:\n";
    for (int id : manager.getPatientIDsInOrder()) {
        std::cout << "  " << id << ") " << manager.getPatients().at(id).getFullName() << "\n";
    }
    int patientID = readInt("~Select Patient ID from above: ");
    while (manager.getPatients().count(patientID) == 0) {
        std::cout << "Unknown patient ID. Try again.\n";
        patientID = readInt("~Select Patient ID from above: ");
    }

    // display providers in order by ID
    std::vector<int> providerIds;
    for (const auto& entry : manager.getProviders()) {
        providerIds.push_back(entry.first);
    }
    // sort provider IDs to display them in order
    std::sort(providerIds.begin(), providerIds.end());
    std::cout << "\nChoose Provider:\n";
    for (int id : providerIds) {
        const Provider& provider = manager.getProviders().at(id);
        std::cout << "  " << id << ") Dr. " << provider.getFullName() << "\n";
    }
    int providerID = readInt("~Select Provider NPI from above: ");
    while (manager.getProviders().count(providerID) == 0) {
        std::cout << "Unknown provider NPI. Try again.\n";
        providerID = readInt("~Select Provider NPI from above: ");
    }

    // define the available appointment types
    const std::vector<AppointmentType> types = {
        AppointmentType::FollowUp, AppointmentType::Checkup, AppointmentType::NewPatient
    };

    // display appointment types and prompt for selection
    std::cout << "\nPlease select your appointment type:\n";
    for (size_t i = 0; i < types.size(); i++) {
        std::cout << "  " << i + 1 << ") " << toString(types[i]) << " (" << getDurationMinutes(types[i]) << " min)\n";
    }
    int typeChoice = readInt("~Select type from above: ");
    while (typeChoice < 1 || typeChoice > static_cast<int>(types.size())) {
        std::cout << "Choose a listed type. Try again.\n";
        typeChoice = readInt("~Select type from above: ");
    }
    AppointmentType type = types[typeChoice - 1];


    int year;
    int month;
    int day;
    std::cout << "There are only appointments available for December 2026 and January 2027\nPlease enter a the year (2026 0r 2027)\n";
    year = readInt("Selected year: ");

    while (year < 2026 || year > 2027) {
        std::cout << "Invaild year Please try again\n";
        year = readInt("Selected year: ");
    }

    if (year == 2026) {
        month = 12;
        std::cout << "Month had been set for December\n";

        day = readInt("Select a Day for: ");
        while (day < 1 || day > 31) {
            std::cout << "Invaild date Please try again\n";
            day = readInt("Selected Day: ");
        }
    } else {
        month = 1;
        std::cout << "Month had been set for January\n Only one 1/1/2027-1/8/2027 is available for scheduling\n";

        day = readInt("Select a Day for: ");
        while (day < 1 || day > 8) {
            std::cout << "Invaild date Please try again\n";
            day = readInt("Selected Day: ");
        }
    }

    DateTime date{year, month, day, 0, 0};

    // const Provider& provider = manager.getProviders().at(providerID);

    // get available times for the provider and type
    std::vector<DateTime> times = manager.getProviderWorkingTimes(providerID, date, type);
    if (times.empty()) {
        std::cout << "No working times for this provider and appointment type.\n\n";
        return;
    }

    // display available times and prompt for selection
    std::cout << "\nProvider Available Times:\n";
    for (size_t i = 0; i < times.size(); i++) {
        std::cout << "  " << i + 1 << ") " << times[i].toString() << "\n";
    }
    int timeChoice = readInt("~Select a line: ");
    while (timeChoice < 1 || timeChoice > static_cast<int>(times.size())) {
        std::cout << "Choose a listed time. Try again.\n";
        timeChoice = readInt("~Select a line: ");
    }
    DateTime start = times[timeChoice - 1];

    int choice;
    int requestID;

    int appointmentID = manager.bookAppt(patientID, providerID, start, type);
    if (appointmentID == -1) {
        std::cout << "Error: Appointment could not be scheduled. The time is not available.\n\n";
        
        //If appointment can't not be scheduled, attempt waitlist
        choice = readInt("~Would you like to join the waitlist? (0 = yes, 1 = no): ");

        while (choice != 0 && choice != 1) {
            choice = readInt("~Please enter 0 or 1: ");
        }

        if (choice == 0) {
            appointmentID = manager.addApptWaitlist(patientID, providerID, start, type);
            if (appointmentID == -1) {
                std::cout << "Could not create waitlisted appointment\n";
                return;
            }

            requestID = waitlist.waitlistAddition(providerID, patientID, appointmentID, start, type);
            if (requestID == -1) {
                std::cout << "Could not add the waitlist request.\n";
                return;
            }

            std::cout << "Appointment has been added to the waitlist!\n";
            std::cout << "Request ID: " << requestID << "\n";
            std::cout << "Appointment ID: " << appointmentID << "\n\n";
        } else {
            std::cout << "No appointment scheduled or waitlisted. Exiting menu.\n\n";
            return;
        }

        return;
    }
    std::cout << "\n====================================\n"
              << "       Appointment Created\n"
              << "====================================\n"
              << "Created Appointment #" << appointmentID << "\n\n"
              << "Patient Info:\n"
              << "  Patient ID: " << patientID << "\n"
              << "  Name:       " << manager.getPatients().at(patientID).getFullName() << "\n\n"
              << "Provider Info:\n"
              << "  NPI:        " << providerID << "\n"
              << "  Name:       Dr. " << manager.getProviders().at(providerID).getFullName() << "\n\n"
              << "Time:         " << start.toString() << "\n"
              << "Type:         " << toString(type) << " (" << getDurationMinutes(type) << " min)\n"
              << "====================================\n\n";
}

// lets staff set a provider's availability for the next four weeks
void manageProviderAvailability(AppointmentManager& manager) {
    printHeader("5. Manage Provider Availability");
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

    std::cout << "\nChoose Provider:\n";
    for (int id : providerIDs) {
        const Provider& provider = manager.getProviders().at(id);
        std::cout << "  " << id << ") Dr. " << provider.getFullName() << "\n";
    }

    // Prompt for provider ID and validate
    int providerID = readInt("~Select provider NPI from above: ");
    while (manager.getProviders().count(providerID) == 0) {
        std::cout << "Unknown provider ID. Try again.\n";
        providerID = readInt("~Select provider NPI from above: ");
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
            << "Provider NPI: " << providerID << "\n"
            << "Provider: Dr. " << manager.getProviders().at(providerID).getFullName() << "\n"
            << "Working days: " << daysAdded << " days over 4 weeks\n"
            << "Hours: 9:00 AM - 12:00 PM and 1:00 PM - 5:00 PM\n"
            << "Schedule:\n";

    for (const std::string& date : scheduledDates) {
        std::cout << " -" << date << "\n";
    }
    std::cout << "------------------------\n\n"; // closing line
}

//Finds a schduled appointment
bool isValidAppointment (const Appointment& appointment, int appointmentID,
int patientID, int providerID) {
    return appointment.getAppointmentID() == appointmentID &&
           appointment.getPatientID() == patientID &&
           appointment.getProviderID() == providerID &&
           appointment.getStatus() == AppointmentStatus::Scheduled;
}

//Finds waitlisted appointment
bool isValidRequest (const WaitListEntry request, int requestID, int patientID, int providerID) {
    return request.requestID == requestID &&
           request.patientID == patientID &&
           request.providerID == providerID;
}

// Cancels appointments
void cancelAppointment(AppointmentManager& manager, Waitlist& waitlist) {
    printHeader("10. Cancel Appointments");
    if (manager.getPatients().empty()) {
        std::cout << "No patients registered yet. Add a patient first.\n\n";
        return;
    }

    //Displays patients
    std::cout << "\nChoose Patient:\n";
    
    for (int id : manager.getPatientIDsInOrder()) {
        std::cout << "  " << id << ") " << manager.getPatients().at(id).getFullName() << "\n";
    }
    int patientID = readInt("~Select Patient ID from above: ");
    while (manager.getPatients().count(patientID) == 0) {
        std::cout << "Unknown patient ID. Try again.\n";
        patientID = readInt("~Select Patient ID from above: ");
    }

    //Displays providers
    std::vector<int> providerIds;
    
    for (const auto& entry : manager.getProviders()) {
        providerIds.push_back(entry.first);
    }
    
    std::sort(providerIds.begin(), providerIds.end());
    std::cout << "\nChoose Provider:\n";
    
    for (int id : providerIds) {
        const Provider& provider = manager.getProviders().at(id);
        std::cout << "  " << id << ") Dr. " << provider.getFullName() << "\n";
    }
    int providerID = readInt("~Select Provider NPI from above: ");
    
    while (manager.getProviders().count(providerID) == 0) {
        std::cout << "Unknown provider NPI. Try again.\n";
        providerID = readInt("~Select Provider NPI from above: ");
    }

    // Display found schdeduled appointments
    bool foundAppointments = false;
    int appointmentStatus;

    std::cout << "\nAppointment Status:\n"
              << "1. Scheduled\n"
              << "2. Waitlisted\n"
              << "3. Unsure\n";
    appointmentStatus = readInt("~Select appointment status (1-3): ") - 1;

    //Check status input
    while (appointmentStatus < 0 || appointmentStatus > 2) {
        std::cout << "Invalid status number. Try again.\n";
        appointmentStatus = readInt("~Select appointment status (1-3): ") - 1;
    }

    if (appointmentStatus == 0) {
        //Searching for Scheduled Appointments
        std::cout << "\nScheduled Appointments:\n";
        //Goes through Scheduled appointments
        for (const Appointment& appointment : manager.getAppointments()) {
            if (appointment.getPatientID() == patientID &&
                appointment.getProviderID() == providerID &&
                appointment.getStatus() == AppointmentStatus::Scheduled) {
                
                foundAppointments = true;
                
                //Displaying all appointment(s) found
                std::cout << "Appointment #" << appointment.getAppointmentID() << "\n";
                std::cout << "Patient ID:    " << appointment.getPatientID() << "\n";
                std::cout << "Provider NPI:  " << appointment.getProviderID() << "\n";
                std::cout << "Date and Time: " << appointment.getDateTime().toString() << "\n";
                std::cout << "Type:          " << toString(appointment.getType()) << "\n";
                std::cout << "Status:        " << appointment.toStringAppStatus(appointment.getStatus()) << "\n";
                std::cout << "Duration:      " << appointment.getDurationMinutes() << " minutes\n";
                std::cout << "--------------------------\n";
            }
        }

        //Checking if appointments were found
        if (!foundAppointments) {
            std::cout << "No scheduled appointments found.\n\n";
            return;
        }

        //Asking which appointment to cancel
        int appointmentID = readInt("~Enter Appointment # to cancel: ");

        DateTime appointmentDate;
        const auto& appointments = manager.getAppointments();

        //Checking if the selected appointment belongs to this patient/provider
        auto found = std::find_if(
            appointments.begin(),
            appointments.end(),
            [appointmentID, patientID, providerID](const Appointment& appointment) {
                return isValidAppointment(appointment, appointmentID, patientID, providerID);
            }
        );

        while (found == appointments.end()) {
            std::cout << "Invalid Appointment ID. Try again.\n";
            appointmentID = readInt("~Enter Appointment # to cancel: ");

            found = std::find_if(
                manager.getAppointments().begin(),
                manager.getAppointments().end(),
                [appointmentID, patientID, providerID](const Appointment& appointment) {
                    return isValidAppointment(appointment, appointmentID, patientID, providerID);
                }
            );
        }

        appointmentDate = found->getDateTime();

        //Canceling appointment
        bool success = manager.cancelAppointment(appointmentID);

        if (success) {
            std::cout << "--------------------------\n";
            std::cout << "Appointment successfully cancelled!\n";
            std::cout << "--------------------------\n";

            manager.updateWaitlist(providerID, appointmentDate, waitlist);
        }
        else {
            std::cout << "Unable to cancel appointment.\n\n";
        }
    } else if (appointmentStatus == 1) {
        //Searching for waitlisted appointments
        std::cout << "\nWaitlisted Appointments:\n";

        for (const WaitListEntry& request : waitlist.getRequests()) {
            if (request.patientID == patientID && request.providerID == providerID) {
                //
                foundAppointments = true;

                //Displaying all appointment(s) found
                std::cout << "Request #" << request.requestID << "\n";
                std::cout << "Patient ID:    " << request.patientID << "\n";
                std::cout << "Provider NPI:  " << request.providerID << "\n";
                std::cout << "Date and Time: " << request.requestedTime.toString() << "\n";
                std::cout << "Type:          " << toString(request.type) << "\n";
                std::cout << "--------------------------\n";
            }
        }

        //Checking if appointments were found
        if (!foundAppointments) {
            std::cout << "No matching appointments found.\n\n";
            return;
        }

        //Asking which waitlisted appointment to remove
        int requestID = readInt("~Enter Request # to cancel: ");

        std::vector<WaitListEntry> reqs = waitlist.getRequests();

        //Checking if the selected appointment belongs to this patient/provider
        auto found = std::find_if (
                reqs.begin(),
                reqs.end(),
                [requestID, patientID, providerID](const WaitListEntry& request) {
                    return isValidRequest(request, requestID, patientID, providerID);
                }
        );

        while (found == reqs.end()) {
            std::cout << "Invalid Request ID. Try again.\n";
            requestID = readInt("~Enter Request # to cancel: ");

            found = std::find_if(
                reqs.begin(),
                reqs.end(),
                [requestID, patientID, providerID](const WaitListEntry& request) {
                    return isValidRequest(request, requestID, patientID, providerID);
                }
            );
        }
        
        int appID = found->appointmentID;
        DateTime appDate = found->requestedTime;
        //Canceling appointment
        if (manager.cancelWaitlistedAppointment(appID)) {
            bool success = waitlist.removeRequest(requestID);
            manager.updateWaitlist(providerID, appDate, waitlist);

            if (success) {
                std::cout << "Waitlisted Appointment successfully cancelled!\n\n";
            }
            else {
                std::cout << "Unable to cancel waitlisted appointment.\n\n";
            }
        }
        
    } else if (appointmentStatus == 2) {
        //Searching all appointments
        std::cout << "\nAll Appointments:\n";

        //Goes through all appointments
        for (const Appointment& appointment : manager.getAppointments()) {
            if (appointment.getPatientID() == patientID &&
                appointment.getProviderID() == providerID) {  
                foundAppointments = true;
                
                //Displaying all appointment(s) found

                //If it is a waitlisted appointment get requestID
                if (appointment.getStatus() == AppointmentStatus::Waitlisted) {
                    //Getting all waitlist requests
                    std::vector<WaitListEntry> requests = waitlist.getRequests();

                    //Searching for the matching request
                    auto foundRequest = std::find_if(
                        requests.begin(),
                        requests.end(),
                        [&appointment](const WaitListEntry& request) {
                            return request.patientID == appointment.getPatientID() &&
                                request.providerID == appointment.getProviderID() &&
                                request.requestedTime == appointment.getDateTime();
                        }
                    );

                    if (foundRequest != requests.end()) {
                        std::cout << "Request #" << foundRequest->requestID << "\n";
                    }
                } else if (appointment.getStatus() == AppointmentStatus::Scheduled) {
                    std::cout << "Appointment #" << appointment.getAppointmentID() << "\n";
                } else {
                    std::cout << "Unable to Identify appointment!\n";
                }

                std::cout << "Patient ID:    " << appointment.getPatientID() << "\n";
                std::cout << "Provider NPI:  " << appointment.getProviderID() << "\n";
                std::cout << "Date and Time: " << appointment.getDateTime().toString() << "\n";
                std::cout << "Type:          " << toString(appointment.getType()) << "\n";
                std::cout << "Status:        " << appointment.toStringAppStatus(appointment.getStatus()) << "\n";
                std::cout << "Duration:      " << appointment.getDurationMinutes() << " minutes\n";

                std::cout << "--------------------------\n";
            }    
        }

        //Checking if appointments were found
        if (!foundAppointments) {
            std::cout << "No matching appointments found.\n\n";
            return;
        }

        int appChoice;
        //Asking what is the desired appointment status
        std::cout << "\nAppointment Status:\n"
                  << "1. Scheduled\n"
                  << "2. Waitlisted\n"
                  << "3. Exit Cancellation Menu\n";
        appChoice = readInt("~Select appointment status (1-3): ") - 1;

        while (appChoice < 0 || appChoice > 2) {
            std::cout << "Invalid status number. Try again.\n";
            appChoice = readInt("~Select appointment status (1-3): ") - 1;
        }

        if (appChoice == 0) {
            //Scheduled appointment cancelation
            //Asking which appointment to cancel
            int appointmentID = readInt("~Enter Appointment # to cancel: ");

            DateTime appointmentDate;
            const auto& appointments = manager.getAppointments();

            //Checking if the selected appointment belongs to this patient/provider
            auto found = std::find_if(
                appointments.begin(),
                appointments.end(),
                [appointmentID, patientID, providerID](const Appointment& appointment) {
                    return isValidAppointment(appointment, appointmentID, patientID, providerID);
                }
            );

            while (found == appointments.end()) {
                std::cout << "Invalid Appointment ID. Try again.\n";
                appointmentID = readInt("~Enter Appointment # to cancel: ");

                found = std::find_if(
                    appointments.begin(),
                    appointments.end(),
                    [appointmentID, patientID, providerID](const Appointment& appointment) {
                        return isValidAppointment(appointment, appointmentID, patientID, providerID);
                    }
                );
            }

            appointmentDate = found->getDateTime();

            //Canceling appointment
            bool success = manager.cancelAppointment(appointmentID);

            if (success) {
                std::cout << "Appointment successfully cancelled!\n\n";
                manager.updateWaitlist(providerID, appointmentDate, waitlist);
            }
            else {
                std::cout << "Unable to cancel appointment.\n\n";
            }
        } else if (appChoice == 1) {
            //Waitlist appointment cancelation
            //Asking which waitlisted appointment to remove
            int requestID = readInt("~Enter Request # to cancel: ");

            std::vector<WaitListEntry> reqs = waitlist.getRequests();

            //Checking if the selected appointment belongs to this patient/provider
            auto found = std::find_if (
                    reqs.begin(),
                    reqs.end(),
                    [requestID, patientID, providerID](const WaitListEntry& request) {
                        return isValidRequest(request, requestID, patientID, providerID);
                    }
            );

            while (found == reqs.end()) {
                std::cout << "Invalid Request ID. Try again.\n";
                requestID = readInt("~Enter Request # to cancel: ");

                found = std::find_if(
                    reqs.begin(),
                    reqs.end(),
                    [requestID, patientID, providerID](const WaitListEntry& request) {
                        return isValidRequest(request, requestID, patientID, providerID);
                    }
                );
            }
            

            int appID = found->appointmentID;
            DateTime appDate = found->requestedTime;
            //Canceling appointment
            if (manager.cancelWaitlistedAppointment(appID)) {
                bool success = waitlist.removeRequest(requestID);
                manager.updateWaitlist(providerID, appDate, waitlist);

                if (success) {
                    std::cout << "Waitlisted Appointment successfully cancelled!\n\n";
                }
                else {
                    std::cout << "Unable to cancel waitlisted appointment.\n\n";
                }
            }
        } else if (appChoice == 2) {
            //Exiting
            std::cout << "Exiting cancelation menu";
            return;
        } else {
            std::cout << "Error in choosing appointment type in unsure search!";
            return;
        }
    } else {
        std::cout << "Error!";
    }
}

// Prints every registered appointment
void viewAppointments(const AppointmentManager& manager) {
    const std::vector<Appointment>& appointments = manager.getAppointments();

    if (!appointments.empty()) {
        for (const Appointment& appointment : appointments) {
            std::cout << "\n------------------------\n";
            std::cout << "Appointment #" << appointment.getAppointmentID() << std::endl;
            std::cout << "Patient ID:    " << appointment.getPatientID() << std::endl;
            std::cout << "Provider NPI:  " << appointment.getProviderID() << std::endl;
            std::cout << "Date and Time: " << appointment.getDateTime().toString() << std::endl;
            std::cout << "Type:          " << toString(appointment.getType()) << std::endl;
            std::cout << "Status:        " << appointment.toStringAppStatus(appointment.getStatus()) << std::endl;
            std::cout << "Duration:      " << appointment.getDurationMinutes() << " minutes" << std::endl;
            std::cout << "------------------------\n";
        }
    } else {
        std::cout << "No Appointments Scheduled.\n------------------------\n" << std::endl;
    }
}

// prints every registered patient in sorted id order
void viewPatients(const AppointmentManager& manager){
    const std::unordered_map<int, Patient>& patientsRegistered = manager.getPatients();
    if(!patientsRegistered.empty()){
        for (int id : manager.getPatientIDsInOrder()){
            const Patient& patient = patientsRegistered.at(id);
            const Contact& contact = patient.getContact();

        std::cout << "\n------------------------\n";
        std::cout << "ID:      " << id << std::endl;
        std::cout << "Name:    " << patient.getFullName() << std::endl;
        std::cout << "Phone:   " << contact.getPhoneNum() << std::endl;
        std::cout << "Email:   " << contact.getEmail() << std::endl;
        std::cout << "Address: " << contact.getAddress() << std::endl;
        std::cout << "------------------------\n";
        }
    } else {
        std::cout << "No Patients Registered.\n------------------------\n" << std::endl;
    }

}

//Prints every waitlisted appointment
void viewWaitlist(const Waitlist& waitlist) {
    //Getting all waitlist requests
    std::vector<WaitListEntry> listedRequests = waitlist.getRequests();

    //Checking if the waitlist is empty
    if (listedRequests.empty()) {
        std::cout << "\nThere are no waitlisted appointment right now.\n";
        return;
    }

    std::cout << "\n========== Current Waitlist ==========\n";

    //Displaying all waitlisted appointments
    for (const WaitListEntry& request : listedRequests) {
        std::cout << "Requested Date and Time: "
                  << request.requestedTime.toString() << "\n";
        
        std::cout << "Request ID: "
                  << request.requestID << "\n";

        std::cout << "Patient ID: "
                  << request.patientID << "\n";
        
        std::cout << "Provider ID: "
                  << request.providerID << "\n";
        
        std::cout << "--------------------------\n";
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
            const Contact& contact = provider.getContact();

            std::cout << "\n------------------------\n";
            std::cout << "NPI:   " << id << std::endl;
            std::cout << "Name:  Dr. " << provider.getFullName() << std::endl;
            std::cout << "Phone: " << contact.getPhoneNum() << std::endl;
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

    Waitlist waitlist;


    // Load previously saved providers when the program starts
    DataStorage::loadProviders(manager);

    // Load previously saved patients when the program starts
    DataStorage::loadPatients(manager);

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
                << "9. Search Patients / Providers\n"
                << "10. Cancel Appointments\n\n"

                << "0. Exit\n\n"
                << "====================================" << std::endl;

        std::string choice = readLine("~Pick your selection: ");

        if (choice == "1") {
            printHeader("1. Register Patient");
            std::string firstName = AppointmentManager::trimWhitespace(readLine("~First name: "));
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
                DataStorage::savePatients(manager);
                std::cout << "\n====================================\n"
                          << "       Patient Registered\n"
                          << "====================================\n"
                          << "Patient ID: " << id << "\n"
                          << "Name:       " << firstName << " " << lastName << "\n"
                          << "Phone:      " << phone << "\n"
                          << "Email:      " << email << "\n"
                          << "Address:    " << address << "\n"
                          << "====================================\n\n";
            }
            //patient view page
        } else if (choice == "2") {
            printHeader("2. View Patients");
            std::cout << "\nPatients:" << std::endl;
            viewPatients(manager);
            // patient delete page
            if (!manager.getPatients().empty()) {
                std::string input = readLine("~Enter C + Patient ID to remove (example: C3) or X to go back: ");

                if (input == "X" || input == "x") {
                    std::cout << "Returning to main menu.\n";
                } else if (input.length() > 1 && (input[0] == 'C' || input[0] == 'c')) {
                    try {
                        size_t pos;
                        int patientID = std::stoi(input.substr(1), &pos);

                        if (pos != input.length() - 1) {
                            std::cout << "Invalid input.\n";
                        } else {
                            std::string confirm = readLine("~Are you sure you want to remove Patient ID "
                                    + std::to_string(patientID) + "? This also deletes their appointments. (Y/N): ");

                            if (confirm == "Y" || confirm == "y") {
                                if (manager.removePatient(patientID)) {
                                    DataStorage::savePatients(manager);
                                    std::cout << "Patient removed successfully.\n";
                                } else {
                                    std::cout << "Patient not found. Cannot remove.\n";
                                }
                            } else {
                                std::cout << "Patient removal cancelled.\n";
                            }
                        }
                    } catch (...) {
                        std::cout << "Invalid patient ID.\n";
                    }
                } else {
                    std::cout << "Invalid input.\n";
                }
            }

        // Setup for provider
        } else if (choice == "3") {
            printHeader("3. Register Provider");
            std::string firstName = AppointmentManager::trimWhitespace(readLine("~First name: "));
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

                std::cout << "\n====================================\n"
                          << "       Provider Registered\n"
                          << "====================================\n"
                          << "NPI:   " << id << "\n"
                          << "Name:  Dr. " << firstName << " " << lastName << "\n"
                          << "Phone: " << phone << "\n"
                          << "====================================\n\n";
            }
        // addtional setup for provider view 
        } else if (choice == "4") {
            printHeader("4. View Providers");
            std::cout << "\nProviders:" << std::endl;
            viewProviders(manager);

            if (!manager.getProviders().empty()) {
                std::string input = readLine("~Enter C + Provider NPI to remove (example: C3) or X to go back: ");

                if (input == "X" || input == "x") {
                    std::cout << "Returning to main menu.\n";
                } else if (input.length() > 1 && (input[0] == 'C' || input[0] == 'c')) {
                    try {
                        size_t pos;
                        int providerID = std::stoi(input.substr(1), &pos);

                        if (pos != input.length() - 1) {
                            std::cout << "Invalid input.\n";
                        } else {
                            std::string confirm = readLine("~Are you sure you want to remove Provider NPI "
                                    + std::to_string(providerID) + "? (Y/N): ");

                            if (confirm == "Y" || confirm == "y") {
                                if (manager.removeProvider(providerID)) {
                                    DataStorage::saveProviders(manager);
                                    std::cout << "Provider removed successfully.\n";
                                } else {
                                    std::cout << "Provider not found or has appointment records. Cannot remove.\n";
                                }
                            } else {
                                std::cout << "Provider removal cancelled.\n";
                            }
                        }
                    } catch (...) {
                        std::cout << "Invalid provider ID.\n";
                    }
                } else {
                    std::cout << "Invalid input.\n";
                }
            }

        //Manage Provider Availability
        } else if (choice == "5") {
            manageProviderAvailability(manager);
        //Schedule Appointment
        } else if (choice == "6") {
            scheduleAppointment(manager, waitlist);
        } else if (choice == "7") {
            printHeader("7. View Appointments");
            viewAppointments(manager);
        } else if (choice == "8") {
            viewWaitlist(waitlist);
        } else if (choice == "9") {
            searchMenu(manager); // for searching patients and providers by name or phone

        //Cancels appointments
        } else if (choice == "10") {
            cancelAppointment(manager, waitlist);
        //Exits menu
        } else if (choice == "0") {
                break;
        } else { // additional condition, for reattempting the menu if the user input is invalid
            std::cout << "Invalid selection. Please try again.\n------------------------\n";
        }
    }
    return 0;
}
