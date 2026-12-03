#include <gtest/gtest.h>
#include "AppointmentManager.h"
#include "Provider.h"

TEST(ProviderTest, CreateProvider) {
    const Contact contact("617-555-0101", "1 Clinic Way", "tien@example.com");
    Provider provider(42, "Tien", "Le", contact, "Ophthalmologist");

    EXPECT_EQ(provider.getFirstName(), "Tien");
    EXPECT_EQ(provider.getLastName(), "Le");
    EXPECT_EQ(provider.getSpeciality(), "Ophthalmologist");
    EXPECT_EQ(provider.getProviderID(), 42);
    EXPECT_EQ(provider.getContact().getPhoneNum(), contact.getPhoneNum());
}

TEST(ProviderTest, RegisteredProvidersReceiveUniqueIDs) {
    AppointmentManager manager;
    const Contact contact("617-555-0101", "", "");

    const int first = manager.addProvider("Justin", "Bieber", contact, "Primary Care");
    const int second = manager.addProvider("Jennie", "Kim", contact, "Obstetrician");

    ASSERT_GT(first, 0);
    ASSERT_GT(second, 0);
    EXPECT_NE(first, second);
}

TEST(ProviderTest, RejectsInvalidPhoneWithoutRegisteringProvider) {
    AppointmentManager manager;

    EXPECT_EQ(manager.addProvider("Tien", "Le", Contact("555-0101", "", ""), "Primary Care"), -1);
    EXPECT_EQ(manager.addProvider("Tien", "Le", Contact("", "", ""), "Primary Care"), -1);
    EXPECT_TRUE(manager.getProviders().empty());
}
