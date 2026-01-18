#include "Chatmanager.h"
#include "Chatdata.h"
#include <unordered_set>
#include <iostream>
#include <QDebug>



using namespace std;

Chatmanager::RoomPtr Chatmanager::getChatRoom(const string& id) {
    auto& m = Chatdata::getRooms();
    auto it = m.find(id);
    return (it != m.end()) ? it->second : nullptr;
}

Chatmanager::RoomPtr Chatmanager::addChatRoom(Chatroom& room) {
    string id = Chatdata::generateChatRoomID();
    room.setChatRoomID(id);

    // Create a shared pointer to the room
    auto ptr = std::make_shared<Chatroom>(room);

    Chatdata::getRooms()[id] = ptr;

    const auto& userIds = room.getUserIds();

    auto& users = FileManager::instance().getUsers();

    std::cout << "Creating room " << id << " with " << userIds.size() << " users" << std::endl;
	int count = 0;
    // Associate the room with each user in the room
    for (const std::string& userId : userIds) {
		count++;
        auto userIt = users.find(userId);
        if (userIt != users.end()) {
            std::cout << "Adding room " << id << " to user " << userId << std::endl;
            userIt->second.joinRoom(ptr);
        }
        else {
            std::cout << "Warning: User " << userId << " not found in users map" << std::endl;
        }
    }
    if (count == 2) {
		room.setChatRoomType("one_to_one");
        
	}
	else {
		room.setChatRoomType("group_chat");
    }

    // Save the updated user states
    for (const std::string& userId : userIds) {
        auto userIt = users.find(userId);
        if (userIt != users.end()) {
            FileManager::instance().saveUserState(userIt->second);
        }
    }

    return ptr;
}

void Chatmanager::removeChatRoom(const string& id) {
    auto& m = Chatdata::getRooms();
    if (m.erase(id) == 0)
        std::cout << "ChatRoom ID not found, cannot delete!\n";
}





std::vector<Chatmanager::RoomPtr> Chatmanager::viewChatrooms(const string& currentuser) const
{
    const auto& users = FileManager::instance().getUsers();
    auto it = users.find(currentuser);

    if (it == users.end()) {
        std::cout << "User not found: " << currentuser << std::endl;
        return {};  // Return empty vector if user not found
    }

    std::cout << "Found user: " << currentuser << ", room count: " << it->second.roomsByTime.size() << std::endl;
    return { it->second.roomsByTime.begin(), it->second.roomsByTime.end() };
}

// In Chatmanager.cpp
Chatmanager::RoomPtr Chatmanager::createGroupChat(const string& name,
    const vector<string>& userIds,
    const string& creatorId) {

    Chatroom tmp;
    tmp.setChatRoomName(name);
    tmp.setChatRoomType("group_chat");

    std::unordered_set<string> unique(userIds.begin(), userIds.end());
    unique.insert(creatorId);

    for (const string& id : unique)
        tmp.addUserId(id);

    // Generate ID directly
    string id = Chatdata::generateChatRoomID();
    tmp.setChatRoomID(id);
    auto users = FileManager::instance().getUsers();

    // Create shared pointer and add to rooms
    auto ptr = std::make_shared<Chatroom>(tmp);
    Chatdata::getRooms()[id] = ptr;

    // Add room to all users including the creator
    for (const std::string& userId : userIds) {
        auto userIt = users.find(userId);
        if (userIt != users.end()) {
            std::cout << "Adding room " << id << " to user " << userId << std::endl;
            userIt->second.joinRoom(ptr);
        }
        else {
        }
    }

    if (std::find(userIds.begin(), userIds.end(), creatorId) == userIds.end()) {
        auto creatorIt = users.find(creatorId);
        if (creatorIt != users.end()) {

            creatorIt->second.joinRoom(ptr);
        }
        else {
            std::cout << "Warning: Creator " << creatorId << " not found in users map" << std::endl;
        }
    }

    // Save user states after updating
    for (const std::string& userId : unique) {
        auto userIt = users.find(userId);
        if (userIt != users.end()) {
            FileManager::instance().saveUserState(userIt->second);
        }
    }

    return ptr;
}

void Chatmanager::editgroupchatt(RoomPtr& thisgroup, vector<string>& userIds, string& action) {
    std::cout << "\n=== editgroupchat START ===" << std::endl;
    std::cout << "Action: " << action << std::endl;
    std::cout << "Room ID: " << thisgroup->getChatRoomID() << std::endl;
    std::cout << "Room Type: '" << thisgroup->getChatRoomType() << "'" << std::endl;
    std::cout << "Number of members: " << thisgroup->getUserIds().size() << std::endl;

    if (!thisgroup || thisgroup->getChatRoomType() != "group_chat") {
        std::cout << "Invalid room or not a group chat!" << std::endl;
        return;
    }

    // Get the actual room from Chatdata
    auto& rooms = Chatdata::getRooms();
    auto roomIt = rooms.find(thisgroup->getChatRoomID());
    if (roomIt == rooms.end()) {
        std::cout << "Room not found in Chatdata!" << std::endl;
        return;
    }

    RoomPtr actualRoom = roomIt->second;
    std::unordered_set<string> unique(userIds.begin(), userIds.end());


    vector<string> currentUserIds = actualRoom->getUserIds();


    if (action == "add") {
        std::unordered_set<string> currentusers(currentUserIds.begin(), currentUserIds.end());

        // Get a reference to users but be careful with modifications
        FileManager& fm = FileManager::instance();

        for (const string& userid : unique) {
            if (currentusers.find(userid) != currentusers.end()) {
                std::cout << "User " << userid << " already in room" << std::endl;
                continue;
            }

            std::cout << "Adding user " << userid << " to room" << std::endl;

            // Add user to the actual room
            actualRoom->addUserId(userid);

            // Find and update user - get fresh reference each time
            auto& users = fm.getUsers();
            auto userIt = users.find(userid);
            if (userIt != users.end()) {
                std::cout << "Updating user " << userid << "'s room list" << std::endl;
                userIt->second.joinRoom(actualRoom);

                // Save this user's state immediately
                bool saved = fm.saveUserState(userIt->second);
                std::cout << "User state saved: " << (saved ? "YES" : "NO") << std::endl;
            }
            else {
                std::cout << "User " << userid << " not found in users map!" << std::endl;
            }
        }
    }
    else if (action == "remove") {
        FileManager& fm = FileManager::instance();

        for (const string& userid : unique) {
            std::cout << "Removing user " << userid << " from room" << std::endl;

            auto& users = fm.getUsers();
            auto userIt = users.find(userid);
            if (userIt != users.end()) {
                userIt->second.leaveRoom(actualRoom->getChatRoomID());

                // Save this user's state immediately
                bool saved = fm.saveUserState(userIt->second);
                std::cout << "User state saved: " << (saved ? "YES" : "NO") << std::endl;
            }
        }

        // Create a new vector for the updated user list
        vector<string> newUserList;
        for (const string& existinguser : currentUserIds) {
            if (unique.find(existinguser) == unique.end()) {
                newUserList.push_back(existinguser);
            }
        }

        // Clear and repopulate
        actualRoom->clearUserIds();
        for (const string& user : newUserList) {
            actualRoom->addUserId(user);
        }
    }




    thisgroup = actualRoom;



    Chatdata::saveToFile("chatrooms.txt");


    std::cout << "Saving all users..." << std::endl;
    FileManager& fm = FileManager::instance();
    bool usersSaved = fm.saveUsers(fm.getUsers());
    std::cout << "Users saved: " << (usersSaved ? "YES" : "NO") << std::endl;


}
