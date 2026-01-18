#include "Authenticator.h"
#include <regex>
#include <functional> 
#include <algorithm>  

bool Authenticator::isPasswordStrong(const string& password) {
    if (password.length() < minPasswordLength) {
        return false;
    }

    bool meetsRequirements = true;

    if (requireSpecial && !hasSpecialCharacters(password)) {
        meetsRequirements = false;
    }

    if (requireNumbers && !hasNumbers(password)) {
        meetsRequirements = false;
    }

    if (requireMixedcase && !hasMixedCase(password)) {
        meetsRequirements = false;
    }

    return meetsRequirements;
}

bool Authenticator::isValidPhoneNumber(const string& phoneNumber) {
    regex internationalPattern("\\+20(10|11|12|15)[0-9]{8}");
    regex localPattern("0(10|11|12|15)[0-9]{8}");

    return regex_match(phoneNumber, internationalPattern) ||
        regex_match(phoneNumber, localPattern);
}

string Authenticator::hashPassword(const string& password) {
    hash<string> hasher;
    size_t hashValue = hasher(password);
    return to_string(hashValue);
}

bool Authenticator::verifyPassword(const string& password, const string& hashedPassword) {
    string inputHash = hashPassword(password);
    return (inputHash == hashedPassword);
}

bool Authenticator::authenticateUser(const string& phoneNumber,
    const string& password,
    const unordered_map<string, User>& users) {

    auto it = users.find(phoneNumber);
    if (it != users.end()) {
        return verifyPassword(password, it->second.getPassword());
    }
    return false;
}

bool Authenticator::isValidRegistration(const string& phoneNumber,
    const string& password,
    const unordered_map<string, User>& users) {
    if (!isValidPhoneNumber(phoneNumber)) {
        return false;
    }

    if (users.find(phoneNumber) != users.end()) {
        return false;
    }

    if (!isPasswordStrong(password)) {
        return false;
    }

    return true;
}

bool Authenticator::hasSpecialCharacters(const string& password) {
    return any_of(password.begin(), password.end(), [](char c) {
        return !isalnum(c);
        });
}

bool Authenticator::hasNumbers(const string& password) {
    return any_of(password.begin(), password.end(), [](char c) {
        return isdigit(c);
        });
}

bool Authenticator::hasMixedCase(const string& password) {
    bool hasUpper = any_of(password.begin(), password.end(), [](char c) {
        return isupper(c);
        });

    bool hasLower = any_of(password.begin(), password.end(), [](char c) {
        return islower(c);
        });

    return hasUpper && hasLower;
}