
#include "Provider.h"

int Provider::nextProviderID = 1;

// Initializes provider information and assigns a unique ID
Provider::Provider(const std::string& first,
                   const std::string& last)

    : providerID(nextProviderID++),
      firstName(first),
      lastName(last) {
}

// Restores a provider with an existing ID
Provider::Provider(int id,
                   const std::string& first,
                   const std::string& last)

    : providerID(id),
      firstName(first),
      lastName(last) {

    if (id >= nextProviderID) {
        nextProviderID = id + 1;
    }
}

// 1. to returns the provider ID
int Provider::getProviderID() const {
    return providerID;
}

// 2. to returns the provider's first name
std::string Provider::getFirstName() const {
    return firstName;
}

// 3. to returns the provider's last name
std::string Provider::getLastName() const {
    return lastName;
}

