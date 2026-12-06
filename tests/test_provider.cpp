#include <gtest/gtest.h>
#include <vector>
#include "AppointmentManager.h"
#include "Provider.h"

TEST(ProviderTest, CreateProvider) {
    const Contact contact("617-555-0101", "1 Clinic Way", "tien@example.com");
    Provider provider(42, "Tien", "Le", contact);

    EXPECT_EQ(provider.getFirstName(), "Tien");
    EXPECT_EQ(provider.getLastName(), "Le");
    EXPECT_EQ(provider.getProviderID(), 42);
    EXPECT_EQ(provider.getContact().getPhoneNum(), contact.getPhoneNum());
}

TEST(ProviderTest, RegisteredProvidersReceiveUniqueIDs) {
    AppointmentManager manager;
    const Contact contact("617-555-0101", "", "");

    const int first = manager.addProvider("Justin", "Bieber", contact);
    const int second = manager.addProvider("Jennie", "Kim", contact);

    ASSERT_GT(first, 0);
    ASSERT_GT(second, 0);
    EXPECT_NE(first, second);
}

TEST(ProviderTest, RejectsInvalidPhoneWithoutRegisteringProvider) {
    AppointmentManager manager;

    EXPECT_EQ(manager.addProvider("Tien", "Le", Contact("555-0101", "", "")), -1);
    EXPECT_EQ(manager.addProvider("Tien", "Le", Contact("", "", "")), -1);
    EXPECT_TRUE(manager.getProviders().empty());
}

TEST(ProviderTest, RejectsBlankName) {
    AppointmentManager manager;
    const Contact contact("617-555-0101", "", "");

    EXPECT_EQ(manager.addProvider("   ", "Lee", contact), -1);
    EXPECT_EQ(manager.addProvider("Dana", "   ", contact), -1);
    EXPECT_TRUE(manager.getProviders().empty());
}

TEST(ProviderTest, TrimsName) {
    AppointmentManager manager;
    const Contact contact("617-555-0101", "", "");

    const int id = manager.addProvider(" Dana ", " Lee ", contact);

    ASSERT_GT(id, 0);
    EXPECT_EQ(manager.getProviders().at(id).getFullName(), "Dana Lee");
}

TEST(ProviderTest, TrimsPhone) {
    AppointmentManager manager;
    const Contact contact(" 617-555-0101  ", "", "");

    const int id = manager.addProvider("Dana", "Lee", contact);

    ASSERT_GT(id, 0);
    EXPECT_EQ(manager.getProviders().at(id).getContact().getPhoneNum(), "617-555-0101");
}

TEST(ProviderTest, PaddedPhoneIsFoundBySearch) {
    AppointmentManager manager;
    const int id = manager.addProvider("Dana", "Lee", Contact(" 617-555-0101 ", "", ""));

    const std::vector<const Provider*> matches = manager.searchProvidersByPhone("617-555-0101");

    ASSERT_EQ(matches.size(), 1u);
    EXPECT_EQ(matches[0]->getProviderID(), id);
}
