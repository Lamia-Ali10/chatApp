#pragma once
#include <string>
#include <unordered_map>
#include <memory>
#include "Chatroom.h"

class Chatdata {
private:
    static int nextChatRoomID;
    static std::unordered_map<std::string, std::shared_ptr<Chatroom>> rooms;

public:
    static void loadFromFile(const std::string& filename);
    static void saveToFile(const std::string& filename);
    static std::string generateChatRoomID();

    static std::unordered_map<std::string, std::shared_ptr<Chatroom>>& getRooms() {
        return rooms;
    }
};