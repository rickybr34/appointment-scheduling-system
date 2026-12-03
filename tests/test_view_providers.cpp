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

    manager.addProvider("John", "Smith");
    manager.addProvider("Jane", "Doe");

    const auto& providers = manager.getProviders();

    ASSERT_EQ(providers.size(), 2);
    EXPECT_EQ(providers[0].getFirstName(), "John");
    EXPECT_EQ(providers[1].getFirstName(), "Jane");
}