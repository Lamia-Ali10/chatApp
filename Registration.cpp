#include "Registration.h"
#include <sstream>
#include <iostream>
Registration::Registration(unordered_map<string, User>& users) : m_users(users) {
}

Registration::~Registration() {
}

Registration::RegistrationResult Registration::registerUser(const string& firstName,
    const string& lastName,
    const string& phoneNum,
    const string& password) {
    if (firstName.empty() || lastName.empty() || phoneNum.empty() || password.empty()) {
        return MISSING_REQUIRED_FIELDS;
    }

    if (!Authenticator::isValidPhoneNumber(phoneNum)) {
        return INVALID_PHONE;
    }

    if (m_users.find(phoneNum) != m_users.end()) {
        return PHONE_ALREADY_EXISTS;
    }

    if (!Authenticator::isPasswordStrong(password)) {
        return WEAK_PASSWORD;
    }

    string userId = phoneNum;
    string hashedPassword = Authenticator::hashPassword(password);

    User newUser(userId, firstName, lastName, phoneNum, hashedPassword);
    m_users[phoneNum] = newUser;

    return SUCCESS;
}

