#pragma once
#include <string>
#include <unordered_set>
#include <vector>
#include "Status.h"

class Status;


class Message
{
private:
    std::string                      messageID;
    std::string                      senderID;
    std::string                      text;
    std::string                      chatroomID;
    Status                           status;       // date / time / status string
    std::unordered_set<std::string>  seenBy;       // user-IDs that have read msg

public:
    Message() = default;
    Message(const std::string& id,
        const std::string& sender,
        const std::string& txt,
        const std::string& roomId,
        const Status& st);

    const std::string& getMessageID()  const;
    const std::string& getSenderID()   const;
    const std::string& getText()       const;
    const std::string& getChatroomID() const;
    const Status& getStatus()     const;
    Status& getStatus();

    void setMessageID(const std::string& v);
    void setSenderID(const std::string& v);
    void setText(const std::string& v);
    void setChatroomID(const std::string& v);
    void setStatus(const Status& v);

    bool isSeenBy(const std::string& userId) const;
    void addSeen(const std::string& userId);
    bool seenByEveryone(const std::vector<std::string>& roomUsers) const;

    std::string seenByToString()                         const;
    void        seenByFromString(const std::string& str);
};