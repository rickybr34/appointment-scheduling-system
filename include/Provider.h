#ifndef PROVIDER_H
#define PROVIDER_H

#include <string>

class Provider {
private:
    static int nextProviderID;

    int providerID;
    std::string firstName;
    std::string lastName;
    std::string specialty;

public:
    // Creates a provider with a unique ID
    Provider(const std::string& first,
             const std::string& last,
             const std::string& providerSpecialty);

    // Creates a provider using an existing ID when loading saved data
    Provider(int id,
             const std::string& first,
             const std::string& last,
             const std::string& providerSpecialty);

    // Returns provider information
    int getProviderID() const;
    std::string getFirstName() const;
    std::string getLastName() const;
    std::string getSpecialty() const;
};

#endif