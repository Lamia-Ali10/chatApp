#pragma once
#include <vector>       
#include <string>       
#include <list>  
#include <chrono>
#include<unordered_map>
#include <utility>
#include < iomanip >
using namespace std;

class Chatroom {
private:
    string chatname;
    string chatroomid;
    string chatroomtype;
    vector<string> usersids;
    list<string> messagesids;
    unordered_map<string, string> userLastSeen;
    chrono::system_clock::time_point lastActivity;

private:
    friend class Chatmanager;
    friend class Chatdata;
    friend class QtWidgetsApplication4;

public:

    void setChatRoomID(string id);

  


    Chatroom();
    void setChatRoomType(const string& type);
    void addUserId(string userId);
    void addMessageId(const string& messageId, bool);
    void setChatRoomName(const string& name);

    string getChatRoomID() const;
    string getChatRoomType() const;
    void clearUserIds();
    vector<string> getUserIds() const;
    list<string> getMessageIds() const;
    string getChatRoomName() const;
    void updateLastSeen(string userId, const std::string& timestamp);
    std::string getLastSeen(string userId) const;
    std::string getDisplayLastSeen(string userId) const;
    const std::unordered_map<string, std::string>& getAllLastSeen() const;
    std::vector<std::pair<string, std::string>> getOtherUsersLastSeen(string currentUserId) const;
    std::chrono::system_clock::time_point getLastActivity() const;
    static std::string getCurrentTimestamp();

    static std::string formatDisplayTime(const std::string& timestamp);
    void setLastActivityFromTimestamp(const std::string& timestamp);
    void clear();
};