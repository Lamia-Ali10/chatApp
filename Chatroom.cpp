#include "Chatroom.h"
#include <iostream>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <ctime>

using namespace std;

Chatroom::Chatroom() {}

void Chatroom::setChatRoomID(string id) {
    chatroomid = id;
}

void Chatroom::setChatRoomName(const string& name) {
    chatname = name;
}



void Chatroom::setChatRoomType(const std::string& type) {
    // Trim leading and trailing whitespace before storing
    std::string trimmed = type;
    trimmed.erase(0, trimmed.find_first_not_of(" \t\n\r"));
    trimmed.erase(trimmed.find_last_not_of(" \t\n\r") + 1);
    chatroomtype = trimmed;
}

void Chatroom::addUserId(string userID) {
    usersids.push_back(userID);
}

void Chatroom::addMessageId(const std::string& msgID, bool updateLastActivity) {
    messagesids.push_back(msgID);
    if (updateLastActivity) {
        lastActivity = std::chrono::system_clock::now();
    }
}

void Chatroom::setLastActivityFromTimestamp(const std::string& timestamp) {
    std::tm tm = {};
    std::istringstream iss(timestamp);
    iss >> std::get_time(&tm, "%Y-%m-%d_%H:%M:%S");
    if (iss.fail()) {
        lastActivity = std::chrono::system_clock::now();
        return;
    }
    auto time = std::mktime(&tm);
    lastActivity = std::chrono::system_clock::from_time_t(time);
}

std::chrono::system_clock::time_point Chatroom::getLastActivity() const {
    return lastActivity;
}

string Chatroom::getChatRoomID() const {
    return chatroomid;
}

string Chatroom::getChatRoomName() const {
    return chatname;
}

string Chatroom::getChatRoomType() const {
    return chatroomtype;
}

list<std::string> Chatroom::getMessageIds() const {
    return messagesids;
}

vector<string> Chatroom::getUserIds() const {
    return usersids;
}
void Chatroom::clearUserIds() {
    usersids.clear();
}

void Chatroom::updateLastSeen(string userId, const std::string& timestamp) {
    userLastSeen[userId] = timestamp;
}

std::string Chatroom::getLastSeen(string userId) const {
    auto it = userLastSeen.find(userId);
    return it != userLastSeen.end() ? it->second : "Never";
}

std::string Chatroom::formatDisplayTime(const std::string& timestamp) {
    if (timestamp == "Never") return timestamp;

    std::tm tm = {};
    std::istringstream iss(timestamp);
    iss >> std::get_time(&tm, "%Y-%m-%d_%H:%M:%S");

    if (iss.fail()) {
        return "Invalid timestamp";
    }

    auto now = std::chrono::system_clock::now();
    auto now_time = std::chrono::system_clock::to_time_t(now);
    std::tm now_tm = {};
    localtime_s(&now_tm, &now_time);

    if (tm.tm_year == now_tm.tm_year &&
        tm.tm_mon == now_tm.tm_mon &&
        tm.tm_mday == now_tm.tm_mday) {
        std::ostringstream oss;
        oss << "Today at " << std::put_time(&tm, "%H:%M");
        return oss.str();
    }
    else if (tm.tm_year == now_tm.tm_year &&
        tm.tm_mon == now_tm.tm_mon &&
        tm.tm_mday == now_tm.tm_mday - 1) {
        std::ostringstream oss;
        oss << "Yesterday at " << std::put_time(&tm, "%H:%M");
        return oss.str();
    }
    else {
        std::ostringstream oss;
        oss << std::put_time(&tm, "%b %d at %H:%M");
        return oss.str();
    }
}

std::string Chatroom::getDisplayLastSeen(string userId) const {
    std::string stored = getLastSeen(userId);
    return formatDisplayTime(stored);
}

const std::unordered_map<string, std::string>& Chatroom::getAllLastSeen() const {
    return userLastSeen;
}

std::string Chatroom::getCurrentTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);
    std::tm bt;
    errno_t err = localtime_s(&bt, &in_time_t);
    if (err != 0) {
        return "1970-01-01_00:00:00";
    }
    std::ostringstream ss;
    ss << std::put_time(&bt, "%Y-%m-%d_%H:%M:%S");
    return ss.str();
}

std::vector<std::pair<string, std::string>> Chatroom::getOtherUsersLastSeen(string currentUserId) const {
    std::vector<std::pair<string, std::string>> result;
    for (const auto& entry : userLastSeen) {
        if (entry.first == currentUserId) continue;
        result.emplace_back(entry.first, getDisplayLastSeen(entry.first));
    }
    return result;
}

void Chatroom::clear() {
    usersids.clear();
    messagesids.clear();
    userLastSeen.clear();
}