#include <gtest/gtest.h>
#include "AppointmentManager.h"


TEST(AddPatientTest, NewPatientAdded) {
    AppointmentManager manager;
    Contact contact("123-456-7891", "100 Main st", "jsmith@umb.com");
    EXPECT_EQ(manager.addPatient("John", "Smith", contact), 1);
}

TEST(AddPatientTest, EmptyNameIsRejected) {
    AppointmentManager manager;
    Contact contact("123-456-7891", "100 Main st", "jsmith@umb.com");
    EXPECT_EQ(manager.addPatient("", "Smith", contact), -1);
}

TEST(AddPatientTest, InvalidPhoneIsRejected) {
    AppointmentManager manager;
    Contact contact("1234", "100 Main st", "jsmith@umb.com");
    EXPECT_EQ(manager.addPatient("John", "Smith", contact), -1);
}

TEST(AddPatientTest, UniqueIds) {
    AppointmentManager manager;
    Contact contact1("123-456-7891", "100 Main st", "jsmith@umb.com");
    Contact contact2("987-654-3210", "20 morrissey blvd", "jdoe@umb.com");
    int patient1 = manager.addPatient("John", "Smith", contact1);
    int patient2 = manager.addPatient("Jane", "Doe", contact2);
    EXPECT_EQ(patient2, 2);
}

TEST(PatientTest, WithInheritsPerson) {
    Patient patient(1, "John", "Smith", Contact("123-456-7891", "100 Main st", "jsmith@umb.com"));
    const Person& person = patient;
    EXPECT_EQ(person.getFirstName(), "John");
    EXPECT_EQ(person.getLastName(), "Smith");
    EXPECT_EQ(person.getFullName(), "John Smith");
    EXPECT_EQ(person.getContact().getPhoneNum(), "123-456-7891");
}

TEST(PhoneNumValidationTest, LettersRejected) {
    AppointmentManager manager;
    Contact contact("123a456c1234", "100 Main st", "jsmith@umb.com");
    EXPECT_EQ(manager.addPatient("John", "Smith", contact), -1);
}

TEST(PhoneNumValidationTest, IncorrectFormRejected) {
    AppointmentManager manager;
    Contact contact("(123 123 4567", "100 Main st", "jsmith@umb.com");
    EXPECT_EQ(manager.addPatient("John", "Smith", contact), -1);
}

TEST(PhoneNumValidationTest, IncorrectFormAreaCodeInParen) {
    AppointmentManager manager;
    Contact contact("(123) 123 4567", "100 Main st", "jsmith@umb.com");
    EXPECT_EQ(manager.addPatient("John", "Smith", contact), -1);
}

TEST(PhoneNumValidationTest, Valid10Digits) {
    AppointmentManager manager;
    Contact contact("123-123-4567", "100 Main st", "jsmith@umb.com");
    EXPECT_EQ(manager.addPatient("John", "Smith", contact), 1);
}

TEST(PhoneNumValidationTest, RejectTooManyNumbers) {
    AppointmentManager manager;
    Contact contact("123-456-78901", "100 Main st", "jsmith@umb.com");
    EXPECT_EQ(manager.addPatient("John", "Smith", contact), -1);
}

TEST(TrimWhitespaceTest, RemovesOuterWhitespaceOnly) {
    EXPECT_EQ(AppointmentManager::trimWhitespace(" \t Sara Rose \r\n"), "Sara Rose");
    EXPECT_EQ(AppointmentManager::trimWhitespace("John"), "John");
}

TEST(TrimWhitespaceTest, BlankTextBecomesEmpty) {
    EXPECT_EQ(AppointmentManager::trimWhitespace(""), "");
    EXPECT_EQ(AppointmentManager::trimWhitespace(" \t "), "");
}

TEST(TrimWhitespaceTest, PhoneValidAfterRemovingWhitespace) {
    EXPECT_TRUE(Contact::isPhoneValid(AppointmentManager::trimWhitespace("  123-456-7891 ")));
}

TEST(AddPatientTest, BlankNameIsRejected) {
    AppointmentManager manager;
    Contact contact("123-456-7891", "100 Main st", "jsmith@umb.com");
    EXPECT_EQ(manager.addPatient("   ", "Smith", contact), -1);
    EXPECT_EQ(manager.addPatient("John", " \t ", contact), -1);
    EXPECT_TRUE(manager.getPatients().empty());
}

TEST(AddPatientTest, NamesAreTrimmed) {
    AppointmentManager manager;
    Contact contact("123-456-7891", "100 Main st", "jsmith@umb.com");
    int id = manager.addPatient("  John ", " Smith  ", contact);
    ASSERT_EQ(id, 1);
    EXPECT_EQ(manager.getPatients().at(id).getFullName(), "John Smith");
}

TEST(AddPatientTest, PhoneIsTrimmed) {
    AppointmentManager manager;
    Contact contact("  123-456-7891 \t", "100 Main st", "jsmith@umb.com");
    int id = manager.addPatient("John", "Smith", contact);
    ASSERT_EQ(id, 1);
    const Contact& saved = manager.getPatients().at(id).getContact();
    EXPECT_EQ(saved.getPhoneNum(), "123-456-7891");
    // the rest of the contact is kept as given
    EXPECT_EQ(saved.getAddress(), "100 Main st");
    EXPECT_EQ(saved.getEmail(), "jsmith@umb.com");
}

TEST(AddPatientTest, BlankPhoneIsRejected) {
    AppointmentManager manager;
    Contact contact("   ", "100 Main st", "jsmith@umb.com");
    EXPECT_EQ(manager.addPatient("John", "Smith", contact), -1);
    EXPECT_TRUE(manager.getPatients().empty());
}
