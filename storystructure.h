
#pragma once
#include <string>
#include <unordered_set>

struct User {  
    std::string userID;
    std::unordered_set<std::string> contacts;
    bool visibility;

    User(std::string id, bool v = true) : userID(std::move(id)), visibility(v) {}
    User() = default;
};