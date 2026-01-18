#include "MessageManger.h"
#include "Status.h"
#include "Message.h"
#include "Chatroom.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <unordered_map>
#include <iomanip> 
#include <chrono>
#include <ctime>
#include <vector>

using namespace std;

bool MessageManger::loadMessages()
{
    messages.clear();
    std::ifstream inFile(filename);
    if (!inFile) return false;

    std::string line;
    while (std::getline(inFile, line))
    {
        std::stringstream ss(line);
        std::string id, room, sender, text, date, time, statusType, seenStr;
        std::getline(ss, id, '|');
        std::getline(ss, room, '|');
        std::getline(ss, sender, '|');
        std::getline(ss, text, '|');
        std::getline(ss, date, '|');
        std::getline(ss, time, '|');
        std::getline(ss, statusType, '|');
        std::getline(ss, seenStr);          // last field – might be empty

        Status st(date, time, statusType);
        Message m(id, sender, text, room, st);
        m.seenByFromString(seenStr);

        messages[id] = std::move(m);
    }

    bool needToSave = false;

    for (auto& pair : messages) {
        Message& msg = pair.second;

        if (msg.getStatus().getStatusType() == "seen") continue;

        const std::string& roomId = msg.getChatroomID();
        auto& roomMap = Chatdata::getRooms();
        auto roomIt = roomMap.find(roomId);

        if (roomIt != roomMap.end()) {
            // Get the list of users in this chatroom
            const auto& roomUsers = roomIt->second->getUserIds();

            // Check if everyone has seen this message
            if (msg.seenByEveryone(roomUsers)) {
                // Update status to "seen"
                msg.getStatus().setStatusType("seen");
                needToSave = true;
            }
        }
    }

    // Save changes if needed
    if (needToSave) {
        saveMessages();
    }


    return true;
}
bool MessageManger::saveMessages()
{
    std::ofstream out(filename);
    if (!out) return false;

    for (auto& kv : messages)
    {
        const Message& m = kv.second;
        const Status& st = m.getStatus();
        out << m.getMessageID() << '|'
            << m.getChatroomID() << '|'
            << m.getSenderID() << '|'
            << m.getText() << '|'
            << st.getDateSent() << '|'
            << st.getTimeSent() << '|'
            << st.getStatusType() << '|'
            << m.seenByToString() << '\n';
    }
    return true;
}

string MessageManger::generateMessageID() {
    int maxID = 0;
    for (const auto& pair : messages) {
        string id = pair.first; // Example: "M001"
        if (id.length() >= 4 && id[0] == 'M') {
            int num = stoi(id.substr(1)); // Extract number part
            if (num > maxID) {
                maxID = num;
            }
        }
    }
    int newID = maxID + 1;

    stringstream ss;
    ss << "M" << setfill('0') << setw(3) << newID; // Format with leading zeros

    return ss.str();
}

string MessageManger::getCurrentDate() {
    auto now = chrono::system_clock::now();
    time_t now_time = chrono::system_clock::to_time_t(now);
    tm local_tm;
#ifdef _WIN32
    localtime_s(&local_tm, &now_time); // For Windows
#else
    localtime_r(&now_time, &local_tm); // For POSIX systems
#endif
    stringstream ss;
    ss << put_time(&local_tm, "%Y-%m-%d");
    return ss.str();
}

string MessageManger::getCurrentTime() {
    auto now = chrono::system_clock::now();
    time_t now_time = chrono::system_clock::to_time_t(now);
    tm local_tm;
#ifdef _WIN32
    localtime_s(&local_tm, &now_time); // For Windows
#else
    localtime_r(&now_time, &local_tm); // For POSIX systems
#endif
    stringstream ss;
    ss << put_time(&local_tm, "%H:%M");
    return ss.str();
}

void MessageManger::sendMessage(const string& senderID, const string& chatroomID, const string& text) {
    string messageID = generateMessageID();
    lastCreatedMessageId = messageID; // Store for later retrieval

    // Rest of the function remains the same
    string dateSent = getCurrentDate();
    string timeSent = getCurrentTime();
    string statusType = "unseen";

    Status status(dateSent, timeSent, statusType);
    Message newMessage(messageID, senderID, text, chatroomID, status);

    messages[messageID] = newMessage;
    saveMessages(); // Save changes to file
}



bool MessageManger::UndoMessage(const string& messageID) {
    auto it = messages.find(messageID);
    if (it != messages.end()) {
        messages.erase(it);
        saveMessages(); // Save changes
        return true;
    }
    return false;
}

bool MessageManger::DeleteMessage(const string& messageID) {
    auto it = messages.find(messageID);
    string s = "This Message was Deleted";
    if (it != messages.end()) {
        it->second.setText(s);
        saveMessages(); // Save changes
        return true;
    }
    return false;
}


void MessageManger::markMessagesSeen(const Chatroom& room, const std::string& currentUserId) {
    // Get all users in the room
    const auto& roomUsers = room.getUserIds();
    const std::string& roomId = room.getChatRoomID();

    bool changed = false;

    for (auto& pair : messages) {
        Message& msg = pair.second;

        // Skip messages not in this chatroom
        if (msg.getChatroomID() != roomId) continue;

        if (msg.getSenderID() == currentUserId) continue;

        // Mark as seen by current user (even if already seen)
        bool wasNotSeen = !msg.isSeenBy(currentUserId);
        if (wasNotSeen) {
            msg.addSeen(currentUserId);
            changed = true;

            if (msg.seenByEveryone(roomUsers) && msg.getStatus().getStatusType() != "seen") {
                msg.getStatus().setStatusType("seen");
            }
        }
    }

    if (changed) {
        std::cout << "Saving message changes to file" << std::endl;
        saveMessages();
    }
}
Message* MessageManger::getMessageById(const string& messageID) {
    auto it = messages.find(messageID);
    return it != messages.end() ? &(it->second) : nullptr;
}

void MessageManger::fixAllMessageStatuses() {
    // Load the latest messages
    loadMessages();

    bool anyChanged = false;

    for (auto& pair : messages) {
        std::string messageId = pair.first;
        Message& msg = pair.second;

        // Skip if already seen
        if (msg.getStatus().getStatusType() == "seen") continue;

        std::string roomId = msg.getChatroomID();
        std::string senderId = msg.getSenderID();

        std::string seenByStr = msg.seenByToString();
        std::cout << "Message " << messageId << " seen by: " << seenByStr << std::endl;

        // Get room users
        auto& rooms = Chatdata::getRooms();
        auto roomIt = rooms.find(roomId);
        if (roomIt == rooms.end()) continue;

        const auto& roomUsers = roomIt->second->getUserIds();

        if (roomUsers.size() == 2) {
            // Split seen by string and count
            std::stringstream ss(seenByStr);
            std::string userId;
            std::vector<std::string> seenUsers;

            while (std::getline(ss, userId, ',')) {
                seenUsers.push_back(userId);
            }

            // If both users have seen it, mark as seen
            if (seenUsers.size() >= 2) {
                std::cout << "Marking message " << messageId << " as seen" << std::endl;
                msg.getStatus().setStatusType("seen");
                anyChanged = true;
            }
        }
        // FOR GROUP CHATS: More complex logic
        else {
            // For simplicity, if all users in the room are in the seenBy list, mark as seen
            bool allSeen = true;
            for (const auto& userId : roomUsers) {
                if (!msg.isSeenBy(userId)) {
                    allSeen = false;
                    break;
                }
            }

            if (allSeen) {
                std::cout << "Marking group message " << messageId << " as seen" << std::endl;
                msg.getStatus().setStatusType("seen");
                anyChanged = true;
            }
        }
    }

    // Save changes if any were made
    if (anyChanged) {
        std::cout << "Saving message status changes..." << std::endl;
        saveMessages();
    }
}