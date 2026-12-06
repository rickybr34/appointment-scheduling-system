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

class SearchProvidersByNameTest : public ::testing::Test {
protected:
    AppointmentManager manager;

    void SetUp() override {
        const Contact contact("123-555-7189", "10 Main Blvd", "test@example.com");
        manager.addProvider("Meredith", "Grey", contact);    // 1
        manager.addProvider("Derek", "Shepherd", contact);   // 2
        manager.addProvider("Gregory", "House", contact);    // 3
        manager.addProvider("Miranda", "Bailey", contact);   // 4
    }

    // IDs of the providers returned for query, in the order returned
    std::vector<int> searchIDs(const std::string& query) const {
        std::vector<int> ids;
        for (const Provider* provider : manager.searchProvidersByName(query)) {
            ids.push_back(provider->getProviderID());
        }
        return ids;
    }
};

TEST_F(SearchProvidersByNameTest, MatchesStartOfFirstName) {
    EXPECT_EQ(searchIDs("Mere"), std::vector<int>({1}));
}

TEST_F(SearchProvidersByNameTest, MatchesStartOfLastName) {
    EXPECT_EQ(searchIDs("Shep"), std::vector<int>({2}));
}

TEST_F(SearchProvidersByNameTest, MatchesStartOfFullName) {
    EXPECT_EQ(searchIDs("Derek Shep"), std::vector<int>({2}));
}

TEST_F(SearchProvidersByNameTest, IgnoresCaseAndOuterWhitespace) {
    EXPECT_EQ(searchIDs("  mEREDITH \t"), std::vector<int>({1}));
}

TEST_F(SearchProvidersByNameTest, ReturnsMultipleMatchesSortedByID) {
    // Grey matches by last name, Gregory by first name
    EXPECT_EQ(searchIDs("Gre"), std::vector<int>({1, 3}));
}

TEST_F(SearchProvidersByNameTest, MiddleOfNameReturnsNothing) {
    EXPECT_TRUE(searchIDs("redith").empty());
    EXPECT_TRUE(searchIDs("epherd").empty());
    EXPECT_TRUE(searchIDs("ek Shep").empty());
}

TEST_F(SearchProvidersByNameTest, BlankQueryReturnsNothing) {
    EXPECT_TRUE(searchIDs("").empty());
    EXPECT_TRUE(searchIDs(" ").empty());
    EXPECT_TRUE(searchIDs(" \t ").empty());
}

TEST_F(SearchProvidersByNameTest, UnknownNameReturnsNothing) {
    EXPECT_TRUE(searchIDs("xyz").empty());
}

TEST_F(SearchProvidersByNameTest, ReversedNameOrderReturnsNothing) {
    EXPECT_TRUE(searchIDs("Shepherd Derek").empty());
}

TEST(SearchProvidersByNameEmptyTest, NoProvidersRegistered) {
    AppointmentManager manager;
    EXPECT_TRUE(manager.searchProvidersByName("Meredith").empty());
}

TEST(SearchByNameSeparationTest, PatientsAndProvidersAreSearchedSeparately) {
    AppointmentManager manager;
    const Contact contact("123-555-7189", "10 Main Blvd", "test@example.com");
    manager.addPatient("Denzel", "Washington", contact);
    manager.addProvider("Meredith", "Grey", contact);
    EXPECT_TRUE(manager.searchPatientsByName("Meredith").empty());
    EXPECT_TRUE(manager.searchProvidersByName("Denzel").empty());
}

class SearchPatientsByPhoneTest : public ::testing::Test {
protected:
    AppointmentManager manager;

    void SetUp() override {
        const Contact shared("617-555-1234", "10 Main Blvd", "test@example.com");
        const Contact other("781-555-9876", "22 Oak St", "other@example.com");
        manager.addPatient("Denzel", "Washington", shared);  // 1
        manager.addPatient("Ariana", "Grande", other);       // 2
        manager.addPatient("Pauletta", "Washington", shared);  // 3
    }

    // IDs returned for query, in the order returned
    std::vector<int> searchIDs(const std::string& query) const {
        std::vector<int> ids;
        for (const Patient* match : manager.searchPatientsByPhone(query)) {
            ids.push_back(match->getPatientID());
        }
        return ids;
    }
};

TEST_F(SearchPatientsByPhoneTest, MatchesExactPhone) {
    EXPECT_EQ(searchIDs("781-555-9876"), std::vector<int>({2}));
}

TEST_F(SearchPatientsByPhoneTest, SharedPhoneReturnsEveryoneSortedByID) {
    EXPECT_EQ(searchIDs("617-555-1234"), std::vector<int>({1, 3}));
}

TEST_F(SearchPatientsByPhoneTest, IgnoresOuterWhitespace) {
    EXPECT_EQ(searchIDs("  781-555-9876 \t"), std::vector<int>({2}));
}

TEST_F(SearchPatientsByPhoneTest, OtherFormatsReturnNothing) {
    EXPECT_TRUE(searchIDs("6175551234").empty());
    EXPECT_TRUE(searchIDs("(617) 555-1234").empty());
    EXPECT_TRUE(searchIDs("617 555 1234").empty());
}

TEST_F(SearchPatientsByPhoneTest, IncompleteOrBlankQueryReturnsNothing) {
    EXPECT_TRUE(searchIDs("").empty());
    EXPECT_TRUE(searchIDs("   ").empty());
    EXPECT_TRUE(searchIDs("617-555-123").empty());
    EXPECT_TRUE(searchIDs("617-555-12345").empty());
    EXPECT_TRUE(searchIDs("abc").empty());
}

TEST_F(SearchPatientsByPhoneTest, UnknownPhoneReturnsNothing) {
    EXPECT_TRUE(searchIDs("000-000-0000").empty());
}

TEST(SearchPatientsByPhoneEmptyTest, NoneRegistered) {
    AppointmentManager manager;
    EXPECT_TRUE(manager.searchPatientsByPhone("617-555-1234").empty());
}

class SearchProvidersByPhoneTest : public ::testing::Test {
protected:
    AppointmentManager manager;

    void SetUp() override {
        const Contact shared("617-555-1234", "10 Main Blvd", "test@example.com");
        const Contact other("781-555-9876", "22 Oak St", "other@example.com");
        manager.addProvider("Denzel", "Washington", shared);  // 1
        manager.addProvider("Ariana", "Grande", other);       // 2
        manager.addProvider("Pauletta", "Washington", shared);  // 3
    }

    // IDs returned for query, in the order returned
    std::vector<int> searchIDs(const std::string& query) const {
        std::vector<int> ids;
        for (const Provider* match : manager.searchProvidersByPhone(query)) {
            ids.push_back(match->getProviderID());
        }
        return ids;
    }
};

TEST_F(SearchProvidersByPhoneTest, MatchesExactPhone) {
    EXPECT_EQ(searchIDs("781-555-9876"), std::vector<int>({2}));
}

TEST_F(SearchProvidersByPhoneTest, SharedPhoneReturnsEveryoneSortedByID) {
    EXPECT_EQ(searchIDs("617-555-1234"), std::vector<int>({1, 3}));
}

TEST_F(SearchProvidersByPhoneTest, IgnoresOuterWhitespace) {
    EXPECT_EQ(searchIDs("  781-555-9876 \t"), std::vector<int>({2}));
}

TEST_F(SearchProvidersByPhoneTest, OtherFormatsReturnNothing) {
    EXPECT_TRUE(searchIDs("6175551234").empty());
    EXPECT_TRUE(searchIDs("(617) 555-1234").empty());
    EXPECT_TRUE(searchIDs("617 555 1234").empty());
}

TEST_F(SearchProvidersByPhoneTest, IncompleteOrBlankQueryReturnsNothing) {
    EXPECT_TRUE(searchIDs("").empty());
    EXPECT_TRUE(searchIDs("   ").empty());
    EXPECT_TRUE(searchIDs("617-555-123").empty());
    EXPECT_TRUE(searchIDs("617-555-12345").empty());
    EXPECT_TRUE(searchIDs("abc").empty());
}

TEST_F(SearchProvidersByPhoneTest, UnknownPhoneReturnsNothing) {
    EXPECT_TRUE(searchIDs("000-000-0000").empty());
}

TEST(SearchProvidersByPhoneEmptyTest, NoneRegistered) {
    AppointmentManager manager;
    EXPECT_TRUE(manager.searchProvidersByPhone("617-555-1234").empty());
}

class FindPatientByIdTest : public ::testing::Test {
protected:
    AppointmentManager manager;

    void SetUp() override {
        const Contact contact("617-555-1234", "10 Main Blvd", "test@example.com");
        manager.addPatient("Denzel", "Washington", contact);  // 1
        manager.addPatient("Ariana", "Grande", contact);      // 2
    }
};

TEST_F(FindPatientByIdTest, ReturnsMatchingPerson) {
    const Patient* found = manager.findPatientById(2);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->getPatientID(), 2);
    EXPECT_EQ(found->getFullName(), "Ariana Grande");
}

TEST_F(FindPatientByIdTest, UnknownIdReturnsNull) {
    EXPECT_EQ(manager.findPatientById(99), nullptr);
    EXPECT_EQ(manager.findPatientById(0), nullptr);
    EXPECT_EQ(manager.findPatientById(-1), nullptr);
}

TEST(FindPatientByIdEmptyTest, NoneRegistered) {
    AppointmentManager manager;
    EXPECT_EQ(manager.findPatientById(1), nullptr);
}

class FindProviderByIdTest : public ::testing::Test {
protected:
    AppointmentManager manager;

    void SetUp() override {
        const Contact contact("617-555-1234", "10 Main Blvd", "test@example.com");
        manager.addProvider("Denzel", "Washington", contact);  // 1
        manager.addProvider("Ariana", "Grande", contact);      // 2
    }
};

TEST_F(FindProviderByIdTest, ReturnsMatchingPerson) {
    const Provider* found = manager.findProviderById(2);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->getProviderID(), 2);
    EXPECT_EQ(found->getFullName(), "Ariana Grande");
}

TEST_F(FindProviderByIdTest, UnknownIdReturnsNull) {
    EXPECT_EQ(manager.findProviderById(99), nullptr);
    EXPECT_EQ(manager.findProviderById(0), nullptr);
    EXPECT_EQ(manager.findProviderById(-1), nullptr);
}

TEST(FindProviderByIdEmptyTest, NoneRegistered) {
    AppointmentManager manager;
    EXPECT_EQ(manager.findProviderById(1), nullptr);
}

TEST(FindByIdSeparationTest, PatientAndProviderIdsAreSeparate) {
    const Contact contact("617-555-1234", "10 Main Blvd", "test@example.com");

    AppointmentManager onlyPatient;
    onlyPatient.addPatient("Denzel", "Washington", contact);
    EXPECT_EQ(onlyPatient.findProviderById(1), nullptr);

    AppointmentManager onlyProvider;
    onlyProvider.addProvider("Meredith", "Grey", contact);
    EXPECT_EQ(onlyProvider.findPatientById(1), nullptr);
}
