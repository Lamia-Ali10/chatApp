#pragma once
#include <memory>
#include <string>
#include <vector>
#include "Chatroom.h"
#include "FileManager.h"
#include"User.h"
#include"Login.h"
class Chatmanager {
public:
    using RoomPtr = std::shared_ptr<Chatroom>;

    Chatmanager() = default;
    void editgroupchatt(RoomPtr&, vector<string>& userIds, string& action);

    RoomPtr getChatRoom(const std::string& id);
    RoomPtr addChatRoom(Chatroom& room);
    void removeChatRoom(const std::string& id);


    std::vector<RoomPtr> viewChatrooms(const std::string& currentUser) const;

    RoomPtr  createGroupChat(const string& name,
        const vector<string>& userIds,
        const string& creatorId);
};