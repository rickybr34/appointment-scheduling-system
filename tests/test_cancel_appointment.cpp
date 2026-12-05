#include <gtest/gtest.h>
#include <algorithm>
#include "AppointmentManager.h"

class CancelAppointmentTest : public::testing::Test {
    protected:

    void SetUp() override {
        patientID = manager.addPatient(
            "John", "Smith",
            Contact("123-456-7891", "100 Main st", "jsmith@umb.com")
        );

        providerID = manager.addProvider(
            "Dana", "Lee",
            Contact("617-555-0101", "1 Clinic Way", "dlee@clinic.com"),
            "Family Medicine"
        );

        manager.addAvailability(providerID, at(9, 0), at(12, 0));
    }

    static DateTime at(int hour, int minute) {
        return DateTime{2026, 11, 18, hour, minute};
    }

    bool isListed(AppointmentType type, const DateTime& time) const {
        std::vector<DateTime> times =
            manager.getAvailableTimes(providerID, type);

        return std::find(times.begin(), times.end(), time) != times.end();
    }

    AppointmentManager manager;
    int patientID = -1;
    int providerID = -1;
};

//Testing that a scheduled appointment can be cancelled
TEST_F(CancelAppointmentTest, CancelScheduledAppointment) {

    int appointmentID = manager.bookAppt(
        patientID, providerID, at(10, 0), AppointmentType::Checkup
    );

    ASSERT_GT(appointmentID, 0);

    EXPECT_TRUE(manager.cancelAppointment(appointmentID));
}

//Testing that cancelling an appointment changes its status
TEST_F(CancelAppointmentTest, AppointmentStatusChangesToCanceled) {

    int appointmentID = manager.bookAppt(
        patientID, providerID, at(10, 0), AppointmentType::Checkup
    );

    ASSERT_GT(appointmentID, 0);

    ASSERT_TRUE(manager.cancelAppointment(appointmentID));

    ASSERT_EQ(manager.getAppointments().size(), 1u);

    const Appointment& appointment = manager.getAppointments().front();

    EXPECT_EQ(appointment.getStatus(), AppointmentStatus::Cancelled);
}

//Testing that cancellation makes the previously booked time available
TEST_F(CancelAppointmentTest, CancelledTimeBecomesAvailable) {

    int appointmentID = manager.bookAppt(
        patientID, providerID, at(10, 0), AppointmentType::Checkup
    );

    ASSERT_GT(appointmentID, 0);

    EXPECT_FALSE(isListed(AppointmentType::FollowUp, at(10, 0)));
    EXPECT_FALSE(isListed(AppointmentType::FollowUp, at(10, 15)));

    ASSERT_TRUE(manager.cancelAppointment(appointmentID));

    EXPECT_TRUE(isListed(AppointmentType::FollowUp, at(10, 0)));
    EXPECT_TRUE(isListed(AppointmentType::FollowUp, at(10, 15)));
}

//Testing that an appointment cannot be cancelled twice
TEST_F(CancelAppointmentTest, CannotCancelAppointmentTwice) {

    int appointmentID = manager.bookAppt(
        patientID, providerID, at(10, 0), AppointmentType::Checkup
    );

    ASSERT_GT(appointmentID, 0);

    EXPECT_TRUE(manager.cancelAppointment(appointmentID));

    EXPECT_FALSE(manager.cancelAppointment(appointmentID));
}

//Testing that an invalid appointment ID is rejected
TEST_F(CancelAppointmentTest, UnknownAppointmentIDIsRejected) {

    EXPECT_FALSE(manager.cancelAppointment(999));

    EXPECT_TRUE(manager.getAppointments().empty());
}

//Testing that cancelling an appointment does not delete it
TEST_F(CancelAppointmentTest, CancelledAppointmentRemainsInRecords) {

    int appointmentID = manager.bookAppt(
        patientID, providerID, at(10, 0), AppointmentType::Checkup
    );

    ASSERT_GT(appointmentID, 0);

    ASSERT_TRUE(manager.cancelAppointment(appointmentID));

    EXPECT_EQ(manager.getAppointments().size(), 1u);
    EXPECT_EQ(manager.getAppointments().front().getAppointmentID(),
              appointmentID);
}