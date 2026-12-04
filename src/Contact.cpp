#include "Contact.h"
#include <regex>

Contact::Contact(const std::string& phoneNum, const std::string& address, const std::string& email)
    : m_phoneNum(phoneNum), m_address(address), m_email(email) {}

// Returns true only if the whole phone number string input matches the pattern of:
//  xxx-xxx-xxxx 
bool Contact::isPhoneValid(const std::string& phoneNum) {
    static const std::regex pattern(R"(\d{3}-\d{3}-\d{4})");
    return std::regex_match(phoneNum, pattern);
}

const std::string& Contact::getPhoneNum() const { 
    return m_phoneNum;
}
const std::string& Contact::getEmail() const { 
    return m_email;
}
const std::string& Contact::getAddress() const { 
    return m_address;
}