# Release Notes: v1.0

Release date: December 8, 2026

Version 1.0 is the final engineering release of the Clinic Appointment and Patient Scheduling System, a C++ terminal application that clinic staff use to manage patients, providers, and appointments.

Added:
- Patient Registration (Oct 30)
- Provider Registration (Nov 17)
- View Patients (Nov 24)
- Waitlist Demo (Nov 28)
- Add a Provider Feature (Nov 30)
- Interface Update (Nov 30)
- Provider CSV Storage (Dec 2)
- Create and Add Appointments (Dec 4)
- Search for Patient/Provider (Dec 6)
- Cancel Appointments (Dec 6)
- Patient Storage (Dec 7)
- View Appointment (Dec 7) 

Classes: 
- Provider
- Patient
- Person
- TimeSlot
- Waitlist
- DataStorage
- Contact
- Appointment
- AppointmentManager

Tests:
- test_add_patient.cpp
- test_cancel_appointment.cpp
- test_provider.cpp
- test_remove_patient.cpp
- test_schedule_appointment.cpp
- test_search_functionality.cpp
- test_view_patients.cpp
- test_view_providers.cpp
- test_waitlist.cpp

Limitations:
- Look at docs/technical_debt.md and docs/known_issues.md

### Patient Features

- Register patients with full name, phone number, email address, and mailing address.
- Empty or blank names are rejected, and phone numbers must use this format: XXX-XXX-XXXX.
- View all patients listed in ID order.
- Remove a patient after a confirmation. The patient's appointments are removed and the provider's time slots reopen.

### Provider Features

- Register providers with full name and phone number.
- Empty or blank names are rejected, and phone numbers must use this format: XXX-XXX-XXXX.
- View all providers listed in ID order.
- Remove a provider after confirmation. A provider with appointments can't be removed.
- Manage provider availability by choosing which days (Monday to Friday) each provider works; the hours are 9-12 and 1-5.

### Scheduling

- Book an appointment for a registered patient with a provider.
- Three appointment types: Follow-up (15 min), Checkup (30 min), and New Patient (60 min).
- Only open times that fit the full appointment length are shown.
- Double-booking is prevented: booking closes every time slot the appointment covers.
- If a time is taken, the patient can join the waitlist.

### Viewing and Cancelling Appointments

- View all appointments with appointment ID, patient ID, provider ID, date, time, type, status, and length.
- Cancel a scheduled or waitlisted appointment.
- Cancelling a scheduled appointment reopens its time slots.

### Search

- Search patients or providers by ID, name, or phone number. Name matches by prefix, does not have to be full name.
- Results are listed in ID order.

### Data Storage

- Patient and provider information are saved to `data/patients.csv` and `data/providers.csv` and reload when the program starts.

### Build and Testing

- Built with CMake (C++17).
- Automated tests use Google Test and cover patient registration and provider registration, viewing patient and providers, removal, scheduling, cancellation, search, and the waitlist.
- GitHub Actions CI configures, builds, and runs all tests on every push/pull request.

### Contributions

*Ricardo*
- Appointment scheduling vertical slice (staff workflow on scheduling appointments for registered patients with providers at different times)
- Provider availability and booking management (provider time slots, checking availability, appointment booking, overlap prevention)

*Jennifer*
- Built cancellation system (cancelled scheduled appointments and frees the timeslots)
- Built waitlist system (adding patients when a time is booked, updating the waitlist when a slot opens)

*Sara*

- Patient management (registering, viewing, and removing patients)
- Setup patient data storage (saving and loading patient information using CSV files)
- Search functionality (searching for patients and providers)
- Tests for patient and search features
- Refactoring and cleanup (Person base class for patients, removing the unused specialty field and dead code, fixing demo providers overwriting saved data)
- Helped others with debugging and integration across features
- GitHub Actions CI

*Hoang*
- Provider management (registering,viewing, and removing providers)
- Setup data storage for provider (saving and loading information using CSV file)
- Improvement on provider availability management  (organizing provider time slots and reducing reliance on hardcoded schedules)
- Appointment viewing (displaying scheduled appointments and correctly orders)
- Application structure and interface improvements, as helped organize the overall application, connect different features, improve menu layouts, and make the interface more consistent, readable, and easier to navigate.
- CMake build configuration
