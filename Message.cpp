#include "Message.h"
#include "Status.h"
#include <sstream>

Message::Message(const std::string& id,
    const std::string& sender,
    const std::string& txt,
    const std::string& roomId,
    const Status& st)
    : messageID(id),
    senderID(sender),
    text(txt),
    chatroomID(roomId),
    status(st)
{
    seenBy.insert(senderID);          
}

const std::string& Message::getMessageID()  const { return messageID; }
const std::string& Message::getSenderID()   const { return senderID; }
const std::string& Message::getText()       const { return text; }
const std::string& Message::getChatroomID() const { return chatroomID; }
const Status& Message::getStatus()     const { return status; }
Status& Message::getStatus() { return status; }

void Message::setMessageID(const std::string& v) { messageID = v; }
void Message::setSenderID(const std::string& v) { senderID = v; }
void Message::setText(const std::string& v) { text = v; }
void Message::setChatroomID(const std::string& v) { chatroomID = v; }
void Message::setStatus(const Status& v) { status = v; }

bool Message::isSeenBy(const std::string& userId) const {
    return seenBy.find(userId) != seenBy.end();
}

// Add a user to the seen-by list
void Message::addSeen(const std::string& userId) {
    seenBy.insert(userId);
}

bool Message::seenByEveryone(const std::vector<std::string>& roomUsers) const {

    for (const auto& userId : roomUsers) {
        // Skip the sender - they don't need to "see" their own message
        if (userId == senderID) {
            continue;
        }

        // If any user hasn't seen it, return false
        if (!isSeenBy(userId)) {
            return false;
        }
    }
    return true;
}


std::string Message::seenByToString() const {
    std::string result;
    for (const auto& userId : seenBy) {
        if (!result.empty()) {
            result += ",";
        }
        result += userId;
    }
    return result;
}

void Message::seenByFromString(const std::string& str) {
    seenBy.clear();
    if (str.empty()) {
        return;  // Nothing to parse
    }

    std::istringstream ss(str);
    std::string userId;
    while (std::getline(ss, userId, ',')) {
        if (!userId.empty()) {
            seenBy.insert(userId);
        }
    }
}