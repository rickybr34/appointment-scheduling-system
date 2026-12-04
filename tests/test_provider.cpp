
#include <gtest/gtest.h>
#include "Provider.h"

// Build the tests provider information
TEST(ProviderTest, CreateProvider) {

    // setup examples format
    Provider provider("Tien", "Le");

    EXPECT_EQ(provider.getFirstName(), "Tien");
    EXPECT_EQ(provider.getLastName(), "Le");
    EXPECT_GT(provider.getProviderID(), 0);
}

// Tests that providers receive unique IDs
TEST(ProviderTest, UniqueProviderIDs) {
    Provider provider1("Justin", "Bieber");
    Provider provider2("Jennie", "Kim");

    EXPECT_NE(provider1.getProviderID(),
              provider2.getProviderID());
}
