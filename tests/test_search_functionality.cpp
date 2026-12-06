#include <gtest/gtest.h>
#include <string>
#include <vector>
#include "AppointmentManager.h"

class SearchPatientsByNameTest : public ::testing::Test {
protected:
    AppointmentManager manager;

    void SetUp() override {
        const Contact contact("123-555-7189", "10 Main Blvd", "test@example.com");
        manager.addPatient("Denzel", "Washington", contact);  // 1
        manager.addPatient("Ariana", "Grande", contact);      // 2
        manager.addPatient("Beyonce", "Knowles", contact);    // 3
        manager.addPatient("Gordon", "Ramsey", contact);      // 4
    }

    // IDs of the patients returned for query, in the order returned
    std::vector<int> searchIDs(const std::string& query) const {
        std::vector<int> ids;
        for (const Patient* patient : manager.searchPatientsByName(query)) {
            ids.push_back(patient->getPatientID());
        }
        return ids;
    }
};

TEST_F(SearchPatientsByNameTest, MatchesStartOfFirstName) {
    EXPECT_EQ(searchIDs("Denz"), std::vector<int>({1}));
}

TEST_F(SearchPatientsByNameTest, MatchesStartOfLastName) {
    EXPECT_EQ(searchIDs("Wash"), std::vector<int>({1}));
}

TEST_F(SearchPatientsByNameTest, MatchesStartOfFullName) {
    EXPECT_EQ(searchIDs("Denzel Wash"), std::vector<int>({1}));
    EXPECT_EQ(searchIDs("Denzel Washington"), std::vector<int>({1}));
}

TEST_F(SearchPatientsByNameTest, IgnoresCaseAndOuterWhitespace) {
    EXPECT_EQ(searchIDs("  dENZEL \t"), std::vector<int>({1}));
}

TEST_F(SearchPatientsByNameTest, ReturnsMultipleMatchesSortedByID) {
    // Grande matches by last name, Gordon by first name
    EXPECT_EQ(searchIDs("G"), std::vector<int>({2, 4}));
}

TEST_F(SearchPatientsByNameTest, MiddleOfNameReturnsNothing) {
    EXPECT_TRUE(searchIDs("enzel").empty());
    EXPECT_TRUE(searchIDs("shing").empty());
    EXPECT_TRUE(searchIDs("el Wash").empty());
}

TEST_F(SearchPatientsByNameTest, BlankQueryReturnsNothing) {
    EXPECT_TRUE(searchIDs("").empty());
    EXPECT_TRUE(searchIDs(" ").empty());
    EXPECT_TRUE(searchIDs(" \t ").empty());
}

TEST_F(SearchPatientsByNameTest, UnknownNameReturnsNothing) {
    EXPECT_TRUE(searchIDs("xyz").empty());
}

TEST_F(SearchPatientsByNameTest, ReversedNameOrderReturnsNothing) {
    EXPECT_TRUE(searchIDs("Washington Denzel").empty());
}

TEST(SearchPatientsByNameEmptyTest, NoPatientsRegistered) {
    AppointmentManager manager;
    EXPECT_TRUE(manager.searchPatientsByName("Denzel").empty());
}
