#ifndef LOGIN_H
#define LOGIN_H

#include <string>
#include <unordered_map>
#include "User.h"
#include "Authenticator.h"

using namespace std;

 class Login {
public:
    Login(unordered_map<string, User>& users);
    ~Login();

    enum LoginResult {
        SUCCESS,
        INVALID_CREDENTIALS,
        USER_NOT_FOUND
    };

    LoginResult loginUser(const string& phoneNum, const string& password);
    void logoutUser();

    bool isUserLoggedIn() const;
    User* getCurrentUser();
    static string getCurrentUserPhone();
private:
    unordered_map<string, User>& users;
    bool loggedIn;
    static string currentUserPhone;

};

#endif