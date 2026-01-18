#include "Chatdata.h"
#include "Chatroom.h"
#include "MessageManger.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <chrono>
#include <algorithm>
#include <iomanip>
using namespace std;

int Chatdata::nextChatRoomID = 1;
std::unordered_map<string, std::shared_ptr<Chatroom>> Chatdata::rooms;

void Chatdata::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filename << "\n";
        return;
    }

    std::string line;
    auto room = std::make_shared<Chatroom>();
    const auto& allMessages = MessageManger::instance().getMessages();

    while (std::getline(file, line)) {
        if (line.rfind("ChatRoomID:", 0) == 0) {
            string id = line.substr(12);
            room->setChatRoomID(id);
            try {
                int numID = stoi(id);
                nextChatRoomID = std::max(nextChatRoomID, numID + 1);
            }
            catch (const std::exception&) {
                // Silently ignore if ID is not a valid integer
            }
        }
        else if (line.rfind("Name:", 0) == 0) {
            const size_t prefixLen = 5; // strlen("Name:")
            size_t pos = std::min(prefixLen, line.size());
            // skip optional spaces/tabs after "Name:"
            while (pos < line.size() && (line[pos] == ' ' || line[pos] == '\t')) ++pos;

            
                std::string value = (pos <= line.size()) ? line.substr(pos) : std::string(); // safe
            if (!value.empty() && value.back() == '\r') value.pop_back(); // trim CR if file has \r\n
            room->setChatRoomName(value);
        }
        else if (line.rfind("Type:", 0) == 0) {
            std::string type = line.substr(5);
            // No need to trim here since setChatRoomType will do it
            room->setChatRoomType(type);
        }
        else if (line.rfind("Users:", 0) == 0) {
            room->clearUserIds();
            std::istringstream iss(line.substr(6));
            string uid;
            while (iss >> uid) room->addUserId(uid);
        }
        else if (line.rfind("LastSeen:", 0) == 0) {
            std::istringstream iss(line.substr(9));
            std::string kv;
            while (iss >> kv) {
                auto eq = kv.find('=');
                if (eq != std::string::npos) {
                    string uid = kv.substr(0, eq);
                    std::string ts = kv.substr(eq + 1);
                    room->updateLastSeen(uid, ts);
                }
            }
        }
        else if (line.find("Messages:") != string::npos) {
            stringstream ss(line.substr(line.find(":") + 2));
            string msgId;
            string lastMsgId; // Store only the last message ID

            // Read all message IDs, but only remember the last one
            while (ss >> msgId) {
                lastMsgId = msgId;
                room->addMessageId(msgId, false);
            }

            // Only process the last message ID (most recent)
            if (!lastMsgId.empty()) {
                auto it = allMessages.find(lastMsgId);
                if (it != allMessages.end()) {
                    const Message& msg = it->second;

                    // Convert the timestamp to a string in the format expected by setLastActivityFromTimestamp
                    std::string timestamp = msg.getStatus().getDateSent() + "_" +
                        msg.getStatus().getTimeSent() + ":00";
                    room->setLastActivityFromTimestamp(timestamp);
                }
                else {
                    // Set to epoch time string if message not found
                    room->setLastActivityFromTimestamp("1970-01-01_00:00:00");
                }
            }
            else {
                // Set to epoch time string if no messages
                room->setLastActivityFromTimestamp("1970-01-01_00:00:00");
            }
        }
        else if (line == "---") {
            // Add the room to our collection (last activity already set)
            rooms[room->getChatRoomID()] = room;
            room = std::make_shared<Chatroom>();
        }
    }

    // Handle the last room if file doesn't end with "---"
    if (!room->getChatRoomID().empty()) {
        rooms[room->getChatRoomID()] = room;
    }
}

void Chatdata::saveToFile(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Failed to open file for writing: " << filename << "\n";
        return;
    }

    for (const auto& p : rooms) {
        const Chatroom& room = *p.second;
        file << "ChatRoomID: " << room.getChatRoomID() << '\n';
        file << "Name:" << room.getChatRoomName() << '\n';
        file << "Type:" << room.getChatRoomType() << '\n';

        file << "Users: ";
        for (const string& uid : room.getUserIds()) file << uid << ' ';
        file << '\n';

        file << "LastSeen: ";
        for (const auto& e : room.getAllLastSeen())
            file << e.first << '=' << e.second << ' ';
        file << '\n';

        file << "Messages: ";
        for (const auto& mid : room.getMessageIds()) file << mid << ' ';
        file << "\n---\n";
    }
}

string Chatdata::generateChatRoomID() {
    return to_string(nextChatRoomID++);
}