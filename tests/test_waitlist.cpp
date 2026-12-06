#include <gtest/gtest.h>
#include "Waitlist.h"

class WaitlistTest : public ::testing::Test {
    protected:
        Waitlist waitlist;

        DateTime at(int hour, int minute) {
            return DateTime{2026, 12, 29, hour, minute};
        }
};

//Testing that a new waitlist is empty
TEST_F(WaitlistTest, InitiallyEmpty) {
    EXPECT_TRUE(waitlist.isEmpty());
}

//Testing adding a request
TEST_F(WaitlistTest, AddRequest) {
    int requestID = waitlist.waitlistAddition(
        201, 101, 123, at(14, 0), AppointmentType::FollowUp
    );

    EXPECT_GT(requestID, 0);
    EXPECT_FALSE(waitlist.isEmpty());
    EXPECT_EQ(waitlist.getRequests().size(), 1u);

    std::vector<WaitListEntry> requests = waitlist.getRequests();

    EXPECT_EQ(requests[0].appointmentID, 123);
}

//Testing that multiple requests can be added
TEST_F(WaitlistTest, MultipleRequestsAdded) {
    waitlist.waitlistAddition(201, 101, 123, at(14, 0), AppointmentType::FollowUp);
    waitlist.waitlistAddition(201, 102, 456, at(14, 0), AppointmentType::Checkup);
    waitlist.waitlistAddition(202, 103, 789, at(13, 30), AppointmentType::NewPatient);

    EXPECT_EQ(waitlist.getRequests().size(), 3u);
}

//Testing that request IDs are unique
TEST_F(WaitlistTest, UniqueRequestIDs) {
    int request1 = waitlist.waitlistAddition(
        201, 101, 123, at(14, 0), AppointmentType::FollowUp
    );

    int request2 = waitlist.waitlistAddition(
        201, 102, 456, at(14, 0), AppointmentType::Checkup
    );

    EXPECT_NE(request1, request2);
}

//Testing that requests are returned in chronological order
TEST_F(WaitlistTest, RequestsReturnedInChronologicalOrder) {
    int laterRequest = waitlist.waitlistAddition(
        201, 101, 123, at(14, 0), AppointmentType::FollowUp
    );

    int earlierRequest = waitlist.waitlistAddition(
        201, 102, 456, at(13, 30), AppointmentType::Checkup
    );

    std::vector<WaitListEntry> requests = waitlist.getRequests();

    ASSERT_EQ(requests.size(), 2u);
    EXPECT_EQ(requests[0].requestID, earlierRequest);
    EXPECT_EQ(requests[1].requestID, laterRequest);
}

//Testing removing an existing request
TEST_F(WaitlistTest, RemoveRequest) {
    int requestID = waitlist.waitlistAddition(
        201, 101, 123, at(14, 0), AppointmentType::FollowUp
    );

    EXPECT_TRUE(waitlist.removeRequest(requestID));
    EXPECT_TRUE(waitlist.isEmpty());
}

//Testing removing a request that doesn't exist
TEST_F(WaitlistTest, RemoveUnknownRequest) {
    EXPECT_FALSE(waitlist.removeRequest(999));
}

//Testing removing the same request twice
TEST_F(WaitlistTest, CannotRemoveRequestTwice) {
    int requestID = waitlist.waitlistAddition(
        201, 101, 123, at(14, 0), AppointmentType::FollowUp
    );

    EXPECT_TRUE(waitlist.removeRequest(requestID));
    EXPECT_FALSE(waitlist.removeRequest(requestID));
}