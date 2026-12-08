# Project 8: Clinic Appointment and Patient Scheduling System

**Course:** CS410 – Introduction to Software Engineering  
**Project:** Project 8 – Capstone Project  
**Language:** C++  
**Build System:** CMake

## Contributors

~ **Ricky Brutus**       – [@rickybr34](https://github.com/rickybr34)
~ **Hoang Pham**       – [@hoangdevlab](https://github.com/hoangdevlab)
~ **Jennifer**       – [@jenniferc-boop](https://github.com/jenniferc-boop)
~ **Sara Kenneally**        – [@Saraken222](https://github.com/Saraken222)

================================================================================================================================================

## 1. Project Background and Goal

A small outpatient clinic manages appointments for several healthcare providers. Clinic staff currently coordinate appointments manually and often spend significant time resolving scheduling conflicts, handling cancellations, and contacting patients when earlier appointments become available.

The goal of this project is to develop a **Clinic Appointment and Patient Scheduling System** that helps clinic staff manage patient information, provider information, provider availability, scheduled appointments, cancellations, and patient waitlists.

The system is designed to simplify appointment scheduling, reduce scheduling conflicts, and help clinic staff manage available appointment openings more efficiently.

This project focuses on appointment scheduling operations only. It does not store clinical diagnoses or medical records.
================================================================================================================================================

## 2. Stakeholders

The main stakeholders identified for this project are:

- **The Clinic:** Needs an organized system to manage appointments and scheduling operations.
- **Clinic Staff:** Use the system to register patients and providers, manage availability, schedule appointments, and handle cancellations.
- **Providers:** Have availability schedules that determine when appointments can be booked.
- **Patients:** Request appointments and may be placed on a waitlist when an appointment is unavailable.

================================================================================================================================================

## 3. Current Scope and Features

The system is a C++ console application that provides the following functionality:

| Feature | Description |
|---|---|
| Patient Registration | Register new patients and maintain their information. |
| View Patients | Display registered patient information. |
| Remove Patients | Remove a patient and their associated appointments. |
| Provider Registration | Register healthcare providers. |
| View Providers | Display registered provider information. |
| Provider Availability | Manage provider availability and appointment time slots. |
| Schedule Appointments | Schedule appointments for patients with available providers. |
| View Appointments | Display scheduled appointments and their details. |
| Cancel Appointments | Cancel existing appointments. |
| Search | Search for patients and providers. |
| Waitlist Management | Manage patients waiting for appointment openings. |

The project is being developed incrementally. The features listed above represent the intended current application scope; individual workflows and edge cases may continue to be improved and tested.

================================================================================================================================================

## 4. Setup Instructions

### Prerequisites

Before building the project, install:

- A C++ compiler that supports C++17 or later.
- CMake 3.16 or later.
- Git (optional, for cloning the repository).

### Clone the Repository

```bash
git clone https://github.com/rickybr34/appointment-scheduling-system.git
cd appointment-scheduling-system
```

### macOS

1. Install Xcode Command Line Tools:

```bash
xcode-select --install
```

2. Install CMake using Homebrew:

```bash
brew install cmake
```

3. Verify the installations:

```bash
clang++ --version
cmake --version
```

### Windows

1. Install a C++ development environment, such as Visual Studio with the **Desktop development with C++** workload.
2. Install CMake from the official website:

https://cmake.org/download/

3. Verify the installation in PowerShell:

```powershell
cmake --version
```

### Linux (Ubuntu/Debian)

Install the required development tools:

```bash
sudo apt update
sudo apt install build-essential cmake
```

Verify the installations:

```bash
g++ --version
cmake --version
```

================================================================================================================================================

## 5. Build Instructions

Run the following commands from the project root directory.

### Configure the Project

```bash
cmake -S . -B build
```

### Compile the Application

```bash
cmake --build build
```

CMake creates the `build/` directory and generates the application and test executables.

================================================================================================================================================

## 6. Running the Application

After successfully building the project, run the console application.

**macOS / Linux:**

```bash
./build/ClinicApp
```

**Windows (Visual Studio multi-configuration build):**

```powershell
.\build\Debug\ClinicApp.exe
```

For other Windows CMake generators, the executable may be located directly inside `build/`.

================================================================================================================================================

## 7. Running Tests

The project includes automated tests for major application features.

Run the test suite from the project root:

```bash
ctest --test-dir build --output-on-failure
```

The `--output-on-failure` option displays additional information when a test fails.

### Test Coverage

The test files cover the following areas:

| Test File | Purpose |
|---|---|
| `test_add_patient.cpp` | Patient registration |
| `test_cancel_appointment.cpp` | Appointment cancellation |
| `test_provider.cpp` | Provider functionality |
| `test_remove_patient.cpp` | Patient removal |
| `test_schedule_appointment.cpp` | Appointment scheduling |
| `test_search_functionality.cpp` | Patient and provider searches |
| `test_view_patients.cpp` | Viewing patient information |
| `test_view_providers.cpp` | Viewing provider information |
| `test_waitlist.cpp` | Waitlist functionality |

================================================================================================================================================

## 8. Data Storage and Persistence

The application uses CSV files in the `data/` directory to store application information.

| File | Purpose |
|---|---|
| `data/patients.csv` | Stores patient information. |
| `data/providers.csv` | Stores provider information. |

These files allow application data to be maintained between program executions.

The `DataStorage` class is responsible for the application's data storage functionality.

**Important:** The CSV files contain application data. Keep the existing files when you want to preserve your records. Use test data when experimenting with registration, removal, or scheduling features.

================================================================================================================================================

## 9. Main Menu and User Workflows

When the application starts, users are presented with the main menu.

### Main Menu

```text
====================================
       CLINIC APPOINTMENT SYSTEM
====================================

1. Register Patient
2. View Patients

3. Register Provider
4. View Providers
5. Manage Provider Availability

6. Schedule Appointment
7. View Appointments
9. Search Patients / Providers
10. Cancel Appointments

0. Exit
```

### Main Features

**1. Register Patient**

Register a new patient by entering their personal and contact information.

**2. View Patients**

Display the registered patients and their information.

**3. Register Provider**

Add a new healthcare provider to the system.

**4. View Providers**

Display the providers currently registered in the system.

**5. Manage Provider Availability**

Manage provider availability and the time slots that can be used for appointment scheduling.

**6. Schedule Appointment**

Select a patient, choose a provider, select an appointment type, and choose an available time slot.

**7. View Appointments**

View appointment information, including the appointment ID, patient, provider, date, time, type, status, and duration.

**9. Search Patients / Providers**

Search for registered patients or providers using the available search options.

**10. Cancel Appointments**

Find appointments and cancel the selected appointment.

**Waitlist**

The project also includes waitlist functionality for managing appointment requests when suitable openings are unavailable.

*Note: The main menu shown above reflects the current menu layout. Waitlist viewing is not currently exposed as a numbered main-menu option.*

================================================================================================================================================

## 10. Project Directory Structure

The repository is organized into separate directories for application source code, header files, tests, documentation, and data storage.

```text
project-8/
│
├── CMakeLists.txt
├── README.md
│
├── data/
│   ├── patients.csv
│   └── providers.csv
│
├── docs/
│   ├── architecture.md
│   ├── ClassDiagram.png
│   └── VerticalSlice.png
│
├── include/
│   ├── Appointment.h
│   ├── AppointmentManager.h
│   ├── Contact.h
│   ├── DataStorage.h
│   ├── Patient.h
│   ├── Person.h
│   ├── Provider.h
│   ├── TimeSlot.h
│   └── Waitlist.h
│
├── src/
│   ├── Appointment.cpp
│   ├── AppointmentManager.cpp
│   ├── Contact.cpp
│   ├── DataStorage.cpp
│   ├── Patient.cpp
│   ├── Person.cpp
│   ├── Provider.cpp
│   ├── TimeSlot.cpp
│   ├── Waitlist.cpp
│   └── main.cpp
│
├── tests/
│   ├── test_add_patient.cpp
│   ├── test_cancel_appointment.cpp
│   ├── test_provider.cpp
│   ├── test_remove_patient.cpp
│   ├── test_schedule_appointment.cpp
│   ├── test_search_functionality.cpp
│   ├── test_view_patients.cpp
│   ├── test_view_providers.cpp
│   └── test_waitlist.cpp
│
└── build/                  (generated by CMake)
    ├── ClinicApp
    └── clinic_tests
```

### Directory Descriptions

| Directory / File | Description |
|---|---|
| `include/` | Contains C++ header files and class declarations. |
| `src/` | Contains C++ implementation files and the main application entry point. |
| `tests/` | Contains automated tests for application functionality. |
| `data/` | Stores patient and provider CSV data. |
| `docs/` | Contains project architecture documentation and diagrams. |
| `build/` | Generated by CMake and contains compiled application and test executables. |
| `CMakeLists.txt` | Defines the project build configuration. |
| `README.md` | Provides project information, setup instructions, and usage documentation. |

================================================================================================================================================
## 11. Existing Architecture

The system is organized using object-oriented programming principles. The application separates its responsibilities into classes for patients, providers, appointments, availability, waitlists, and data storage.

### Main Classes

| Class | Responsibility |
|---|---|
| `Person` | Provides shared personal information for people in the system. |
| `Contact` | Handles contact information. |
| `Patient` | Represents a registered patient. |
| `Provider` | Represents a healthcare provider. |
| `Appointment` | Represents an individual appointment. |
| `AppointmentManager` | Coordinates appointment-related operations. |
| `TimeSlot` | Represents an available appointment time slot. |
| `Waitlist` | Handles appointment waitlist information. |
| `DataStorage` | Handles application data storage. |

### Class Diagram

The class diagram illustrates the relationships between the main classes in the system.

![Clinic Appointment System Class Diagram](docs/ClassDiagram.png)

### Architecture Documentation

For more information about the system design and class responsibilities, see:

- [Architecture Documentation](docs/architecture.md)
- [Class Diagram](docs/ClassDiagram_diagram.png)

### Vertical Slice

The vertical slice diagram illustrates an example of how different parts of the system work together to support an application workflow.

![Clinic Appointment System Vertical Slice](docs/Vertical Slice.png)

================================================================================================================================================

## 12. Original Project Requirements

The initial project requirements identified the following responsibilities for the system:

- Maintain patient information.
- Maintain provider information.
- Manage provider availability.
- Schedule appointments.
- Allow appointments to be cancelled.
- Prevent scheduling conflicts.
- Manage patient waitlists.
- Help fill available appointment openings.

### Nonfunctional Requirements

The system should:

- Be easy and convenient for clinic staff to use.
- Respond to user actions within a reasonable amount of time.
- Restrict access to patient information to authorized users.

The project focuses on scheduling operations and does not include clinical diagnoses or medical records.

================================================================================================================================================

## 13. Known Limitations and Future Improvements

Potential areas for future development include:

- Adding user authentication and role-based access.
- Improving access controls for patient information.
- Improving waitlist workflows and appointment-opening notifications.
- Expanding appointment scheduling and conflict-handling scenarios.
- Improving input validation and error handling.
- Expanding automated test coverage.

These items are potential improvements and should not be interpreted as completed functionality.

================================================================================================================================================
