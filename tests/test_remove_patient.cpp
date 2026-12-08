#include <gtest/gtest.h>
#include <algorithm>
#include "AppointmentManager.h"

class RemovePatientTest : public ::testing::Test {
    protected:

    void SetUp() override {
        patientID = manager.addPatient(
            "John", "Smith",
            Contact("123-456-7891", "10 Main st", "jsmith@umb.com")
        );
        otherPatientID = manager.addPatient(
            "Amy", "Jones",
            Contact("111-000-0199", "5 Elm st", "ajones@umb.com")
        );
        providerID = manager.addProvider(
            "Dana", "Lee",
            Contact("098-765-4321", "100 Morrissey Blvd", "dlee@clinic.com")
        );
        manager.addAvailability(providerID, at(9, 0), at(12, 0));
    }

    static DateTime at(int hour, int minute) {
        return DateTime{2026, 11, 18, hour, minute};
    }

    bool isListed(AppointmentType type, const DateTime& time) const {
        std::vector<DateTime> times = manager.getAvailableTimes(providerID, type);
        return std::find(times.begin(), times.end(), time) != times.end();
    }

    // counts how many appointment records belong to this patient
    int countAppointmentsFor(int id) const {
        const std::vector<Appointment>& appointments = manager.getAppointments();
        return std::count_if(appointments.begin(), appointments.end(),
            [id](const Appointment& appointment) {
                return appointment.getPatientID() == id;
            });
    }

    AppointmentManager manager;
    int patientID = -1;
    int otherPatientID = -1;
    int providerID = -1;
};

//Testing that removing an ID that doesnt exist fails
TEST_F(RemovePatientTest, UnknownPatientReturnsFalse) {
    EXPECT_FALSE(manager.removePatient(999));
}

//Testing that the patient is gone after removal
TEST_F(RemovePatientTest, PatientIsRemoved) {
    ASSERT_TRUE(manager.removePatient(patientID));

    EXPECT_EQ(manager.findPatientById(patientID), nullptr);
    EXPECT_NE(manager.findPatientById(otherPatientID), nullptr);
}

//Testing that the same patient cannot be removed twice
TEST_F(RemovePatientTest, RemovingTwiceReturnsFalse) {
    ASSERT_TRUE(manager.removePatient(patientID));

    EXPECT_FALSE(manager.removePatient(patientID));
}

//Testing that all of the patient's appointments are deleted any status
TEST_F(RemovePatientTest, PatientAppointmentsAreDeleted) {
    int scheduledID = manager.bookAppt(
        patientID, providerID, at(9, 0), AppointmentType::FollowUp
    );
    int cancelledID = manager.bookAppt(
        patientID, providerID, at(10, 0), AppointmentType::FollowUp
    );
    int waitlistedID = manager.addApptWaitlist(
        patientID, providerID, at(9, 0), AppointmentType::FollowUp
    );

    ASSERT_GT(scheduledID, 0);
    ASSERT_GT(cancelledID, 0);
    ASSERT_GT(waitlistedID, 0);
    ASSERT_TRUE(manager.cancelAppointment(cancelledID));
    ASSERT_EQ(countAppointmentsFor(patientID), 3);

    ASSERT_TRUE(manager.removePatient(patientID));

    EXPECT_EQ(countAppointmentsFor(patientID), 0);
}

//Test that other patients' appointments are not touched
TEST_F(RemovePatientTest, OtherPatientAppointmentsAreKept) {
    ASSERT_GT(manager.bookAppt(patientID, providerID, at(9, 0), AppointmentType::FollowUp), 0);
    int otherApptID = manager.bookAppt(
        otherPatientID, providerID, at(10, 0), AppointmentType::FollowUp
    );
    ASSERT_GT(manager.bookAppt(patientID, providerID, at(11, 0), AppointmentType::FollowUp), 0);
    ASSERT_GT(otherApptID, 0);

    ASSERT_TRUE(manager.removePatient(patientID));

    ASSERT_EQ(manager.getAppointments().size(), 1u);
    EXPECT_EQ(manager.getAppointments()[0].getAppointmentID(), otherApptID);
    EXPECT_EQ(manager.getAppointments()[0].getStatus(), AppointmentStatus::Scheduled);
}

//Test that a removed patient's booked time opens back up
TEST_F(RemovePatientTest, BookedTimeIsFreed) {
    ASSERT_GT(manager.bookAppt(patientID, providerID, at(10, 0), AppointmentType::Checkup), 0);
    ASSERT_FALSE(isListed(AppointmentType::Checkup, at(10, 0)));

    ASSERT_TRUE(manager.removePatient(patientID));

    EXPECT_TRUE(isListed(AppointmentType::Checkup, at(10, 0)));
}

//Testing that a provider can be removed once their only patient's appointments are gone
TEST_F(RemovePatientTest, ProviderRemovableAfterPatientRemoved) {
    ASSERT_GT(manager.bookAppt(patientID, providerID, at(10, 0), AppointmentType::Checkup), 0);
    ASSERT_FALSE(manager.removeProvider(providerID));

    ASSERT_TRUE(manager.removePatient(patientID));

    EXPECT_TRUE(manager.removeProvider(providerID));
}
