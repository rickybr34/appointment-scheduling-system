#include <algorithm>
#include <iostream>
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
void scheduleAppointment(AppointmentManager& manager, Waitlist& waitlist) {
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

    int choice;
    int requestID;

    int appointmentID = manager.bookAppt(patientID, providerID, start, type);
    if (appointmentID == -1) {
        std::cout << "Error: Appointment could not be scheduled. The time is not available.\n\n";
        
        //If appointment can't not be scheduled, attempt waitlist
        std::cout << "Would you like to join the waitlist? (0 = yes, 1 = no): ";
        choice = readInt("Please enter 0 or 1: ");

        while (choice != 0 && choice != 1) {
            choice = readInt("Please enter 0 or 1: ");
        }

        if (choice == 0) {
            requestID = waitlist.waitlistAddition(providerID, patientID, appointmentID, start, type);

            appointmentID = manager.addApptWaitlist(providerID, patientID, start, type);

            std::cout << "Appointment has been added to the waitlist!\n";
            std::cout << "Request ID: " << requestID << "\n";
            std::cout << "Appointment ID: " << appointmentID << "\n\n";
        } else {
            std::cout << "No appointment scheduled or waitlisted. Exiting menu.\n\n";
            return;
        }

        return;
    }
    std::cout << "\nAppointment " << appointmentID << " scheduled:\n"
              << "  Patient:  " << manager.getPatients().at(patientID).getFullName() << "\n"
              << "  Provider: " << manager.getProviders().at(providerID).getFullName() << "\n"
              << "  Time:     " << start.toString() << "\n"
              << "  Type:     " << toString(type) << " (" << getDurationMinutes(type) << " min)\n\n";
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

// //Finds scheduled appointments
// const Appointment* findScheduleAppointment(const std::vector<Appointment>& appointments,
//                                             int appointmentID, int patientID, int providerID) {
//     auto found = std::find_if(
//         appointments.begin(),
//         appointments.end(),
//         [appointmentID, patientID, providerID](const Appointment& appointment) {
//             return isValidAppointment(
//                 appointment, appointmentID, patientID, providerID);
//         }
//     );

//     if (found == appointments.end()) {
//         return nullptr;
//     }

//     return &(*found);
// }

// Cancels appointments
void cancelAppointment(AppointmentManager& manager, Waitlist& waitlist) {
    if (manager.getPatients().empty()) {
        std::cout << "No patients registered yet. Add a patient first.\n\n";
        return;
    }

    //Displays patients
    std::cout << "\nPatients:\n";
    
    for (int id : manager.getPatientIDsInOrder()) {
        std::cout << "  " << id << ") " << manager.getPatients().at(id).getFullName() << "\n";
    }
    int patientID = readInt("Patient ID: ");
    while (manager.getPatients().count(patientID) == 0) {
        std::cout << "Unknown patient ID. Try again.\n";
        patientID = readInt("Patient ID: ");
    }

    //Displays providers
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

    // Display found schdeduled appointments
    bool foundAppointments = false;
    int appointmentStatus;

    std::cout << "What is the appointment status? (0 = Scheduled, 1 = Waitlisted, 2 = Unsure)";
    appointmentStatus = readInt("Status: ");

    //Check status input
    while (appointmentStatus < 0 || appointmentStatus > 2) {
        std::cout << "invaild status number";
        appointmentStatus = readInt("Status: ");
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
                std::cout << "Appointment ID: "
                        << appointment.getAppointmentID() << "\n";

                std::cout << "Date and Time: "
                        << appointment.getDateTime().toString() << "\n";

                std::cout << "Duration: "
                        << appointment.getDurationMinutes() << " minutes\n";

                std::cout << "--------------------------\n";
            }
        }

        //Checking if appointments were found
        if (!foundAppointments) {
            std::cout << "No scheduled appointments found.\n\n";
            return;
        }

        //Asking which appointment to cancel
        int appointmentID = readInt("Please enter the Appointment ID: ");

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

        while (found == manager.getAppointments().end()) {
            std::cout << "Invalid Appointment ID. Try again.\n";
            appointmentID = readInt("Appointment ID: ");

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
            std::cout << "Appointment successfully cancelled!\n\n";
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
                std::cout << "Request ID: "
                        << request.requestID << "\n";

                std::cout << "Date and Time: "
                        << request.requestedTime.toString() << "\n";

                std::cout << "--------------------------\n";
            }
        }

        //Checking if appointments were found
        if (!foundAppointments) {
            std::cout << "No matching appointments found.\n\n";
            return;
        }

        //Asking which waitlisted appointment to remove
        int requestID = readInt("Please enter the Request ID: ");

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
            requestID = readInt("Request ID: ");

            found = std::find_if(
                reqs.begin(),
                reqs.end(),
                [requestID, patientID, providerID](const WaitListEntry& request) {
                    return isValidRequest(request, requestID, patientID, providerID);
                }
            );
        }
        
        int appID = found->appointmentID;
        //Canceling appointment
        if (manager.cancelWaitlistedAppointment(appID)) {
            bool success = waitlist.removeRequest(requestID);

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
                        std::cout << "Request ID: "
                                << foundRequest->requestID << "\n";
                    }
                } else if (appointment.getStatus() == AppointmentStatus::Scheduled) {
                    std::cout << "Appointment ID: "
                        << appointment.getAppointmentID() << "\n";
                } else {
                    std::cout << "Unable to Identify appointment!\n";
                }

                std::cout << "Date and Time: "
                        << appointment.getDateTime().toString() << "\n";

                std::cout << "Status: "
                        << appointment.toStringAppStatus(appointment.getStatus()) << "\n";

                std::cout << "Duration: "
                        << appointment.getDurationMinutes() << " minutes\n";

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
        std::cout << "What is the status of the appointment you wish to cancel?\n (0 = Scheduled, 1 = Waitlisted, 2 = Exit cancelation menu)";
        appChoice = readInt("Status: ");

        while (appChoice < 0 || appChoice > 2) {
            std::cout << "invaild status number";
            appChoice = readInt("Status: ");
        }

        if (appChoice == 0) {
            //Scheduled appointment cancelation
            //Asking which appointment to cancel
            int appointmentID = readInt("Please enter the Appointment ID: ");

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

            while (found == manager.getAppointments().end()) {
                std::cout << "Invalid Appointment ID. Try again.\n";
                appointmentID = readInt("Appointment ID: ");

                found = std::find_if(
                    appointments.begin(),
                    appointments.end(),
                    [appointmentID, patientID, providerID](const Appointment& appointment) {
                        return isValidAppointment(appointment, appointmentID, patientID, providerID);
                    }
                );
            }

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
            int requestID = readInt("Please enter the Request ID: ");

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
                requestID = readInt("Request ID: ");

                found = std::find_if(
                    reqs.begin(),
                    reqs.end(),
                    [requestID, patientID, providerID](const WaitListEntry& request) {
                        return isValidRequest(request, requestID, patientID, providerID);
                    }
                );
            }
            

            int appID = found->appointmentID;
            //Canceling appointment
            if (manager.cancelWaitlistedAppointment(appID)) {
                bool success = waitlist.removeRequest(requestID);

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

int main() {
    std::cout << "\n====================================\n"
              << "       CLINIC APPOINTMENT SYSTEM\n"
              << "====================================\n" << std::endl;

    AppointmentManager manager;

    Waitlist waitlist;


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
                << "9. Search\n"
                << "10. Cancel Appointments\n\n"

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
        //View Providers
        } else if (choice == "4") {
            std::cout << "View Providers not ready yet!\n\n";
        //Manage Provider Availability
        } else if (choice == "5") {
            std::cout << "Manage Provider Availability not ready yet!\n\n";
        //Schedules appointments
        } else if (choice == "6") {
            scheduleAppointment(manager, waitlist);
        //View Appointments
        } else if (choice == "7") {
            std::cout << "View Appointments not ready yet!\n\n";
        //View Waitlists
        } else if (choice == "8") {
            viewWaitlist(waitlist);
        //Search
        } else if (choice == "9") {
            std::cout << "merge with main\n";
        //Cancels appointments
        } else if (choice == "10") {
            cancelAppointment(manager, waitlist);
        } else if (choice == "0") {
                break;
        } else { // additional condition, for reattempting the menu if the user input is invalid
            std::cout << "Invalid selection. Please try again.\n------------------------\n";
        }
    }
    return 0;
}
