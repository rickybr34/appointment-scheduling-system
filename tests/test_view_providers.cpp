#include <gtest/gtest.h>
#include "AppointmentManager.h"

// Tests that the provider list is empty initially
TEST(ViewProvidersTest, EmptyProviderList) {
    AppointmentManager manager;

    EXPECT_TRUE(manager.getProviders().empty());
}

// Tests that registered providers can be viewed
TEST(ViewProvidersTest, ViewRegisteredProviders) {
    AppointmentManager manager;

    Contact contact("123-444-7289", "12 North Way", "JohnS@gmail.com");
    Contact contact2("321-222-9821", "26 Bark Road", "JaneD@gmail.com");

    manager.addProvider("John", "Smith", contact);
    manager.addProvider("Jane", "Doe", contact2);

    const auto& providers = manager.getProviders();

    ASSERT_EQ(providers.size(), 2);
    EXPECT_EQ(providers[0].getFirstName(), "John");
    EXPECT_EQ(providers[1].getFirstName(), "Jane");
}