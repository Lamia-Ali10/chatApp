#pragma once
#include <string>
#include <unordered_map>
#include "Message.h"
#include "Chatroom.h"
#include "Status.h"
#include "FileManager.h"
class MessageManger {
private:
    std::unordered_map<std::string, Message> messages;
    const std::string filename = "messages.txt";
    std::string       lastCreatedMessageId;

    MessageManger() { loadMessages(); }
    ~MessageManger() { saveMessages(); }

public:
    static MessageManger& instance() {
        static MessageManger s;
        return s;
    }

    bool loadMessages();
    bool saveMessages();

    std::string generateMessageID();
    std::string getCurrentDate();
    std::string getCurrentTime();



    void fixAllMessageStatuses();
    void  sendMessage(const std::string& senderID,
        const std::string& chatroomID,
        const std::string& text);
    bool  UndoMessage(const std::string& messageID);
    bool  DeleteMessage(const std::string& messageID);

    void  markMessagesSeen(const Chatroom& room,
        const std::string& currentUserId);

    Message* getMessageById(const std::string& id);
    const std::unordered_map<std::string, Message>& getMessages() const
    {
        return messages;
    }
    const std::string& getLastCreatedMessageId() const
    {
        return lastCreatedMessageId;
    }
};