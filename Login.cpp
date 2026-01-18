#include "Login.h"

Login::Login(unordered_map<string, User>& users) : users(users), loggedIn(false) {
}

Login::~Login() {
}

Login::LoginResult Login::loginUser(const string& phoneNum, const string& password) {
    auto it = users.find(phoneNum);

    if (it != users.end()) {
        User& user = it->second;
        if (Authenticator::verifyPassword(password, user.getPassword())) {
            currentUserPhone = phoneNum;
            loggedIn = true;
            return SUCCESS;
        }
        return INVALID_CREDENTIALS;
    }

    return USER_NOT_FOUND;
}

void Login::logoutUser() {
    loggedIn = false;
    currentUserPhone.clear();
}

bool Login::isUserLoggedIn() const {
    return loggedIn;
}

User* Login::getCurrentUser() {
    if (loggedIn && !currentUserPhone.empty()) {
        return &(users[currentUserPhone]);
    }
    return nullptr;
}
 string Login::getCurrentUserPhone() {
    return currentUserPhone;
}
std::string Login::currentUserPhone;