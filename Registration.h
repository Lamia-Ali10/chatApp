#ifndef REGISTRATION_H
#define REGISTRATION_H

#include <string>
#include <unordered_map>
#include "User.h"
#include "Authenticator.h"
#include "FileManager.h"
using namespace std;

class Registration {
public:
    Registration(unordered_map<string, User>& users);
    ~Registration();

    enum RegistrationResult {
        SUCCESS,
        INVALID_PHONE,
        PHONE_ALREADY_EXISTS,
        WEAK_PASSWORD,
        MISSING_REQUIRED_FIELDS
    };

    RegistrationResult registerUser(const string& firstName,
        const string& lastName,
        const string& phoneNum,
        const string& password);

private:
    unordered_map<std::string, User>& m_users = FileManager::instance().getUsers();
    
};

#endif 