#pragma once
#ifndef AUTHENTICATOR_H
#define AUTHENTICATOR_H

#include <string>
#include <vector>
#include <unordered_map>
#include "User.h"

using namespace std;

class Authenticator {
public:
    static bool isPasswordStrong(const string& password);
    static bool isValidPhoneNumber(const string& phoneNumber);
    static string hashPassword(const string& password);
    static bool verifyPassword(const string& password, const string& hashedPassword);
    static bool authenticateUser(const string& phoneNumber,
        const string& password,
        const unordered_map<string, User>& users);
    static bool isValidRegistration(const string& phoneNumber,
        const string& password,
        const unordered_map<string, User>& users);

private:
    static const int minPasswordLength = 8;
    static const bool requireSpecial = false;
    static const bool requireNumbers = false;
    static const bool requireMixedcase = false;

    static bool hasSpecialCharacters(const string& password);
    static bool hasNumbers(const string& password);
    static bool hasMixedCase(const string& password);
};

#endif 