#pragma once
#ifndef USER_H
#define USER_H
#include"Chatroom.h"
#include <memory>
#include <set>
#include <string>
#include <vector>
#include <ctime>
#include "json.hpp"
#include <stack>
using json = nlohmann::json;
#include <iostream>
#include <unordered_map>
using namespace std;

class User {
    friend class FileManager;
    friend class Chatmanager;
private:
    string userId;
    string firstName;
    string lastName;
    string phoneNum;
    string passwordHash;


    struct Profile {
        string aboutDescription;
        string photoPath;
        bool visibility;
    } profile;

    struct contact {
        string userId;
        string firstName;
        string lastName;
        string phoneNum;
        bool block;

    };
    unordered_map<string, contact> contacts;

    struct ActivityCmp
    {
        bool operator()(const std::shared_ptr<Chatroom>& a,
            const std::shared_ptr<Chatroom>& b) const
        {
            if (a->getLastActivity() != b->getLastActivity())
                return a->getLastActivity() > b->getLastActivity();
            return a->getChatRoomID() < b->getChatRoomID();
        }
    };
public:
    using RoomPtr = std::shared_ptr<Chatroom>;
    static std::string toLower(std::string s);
    std::set<shared_ptr<Chatroom>, ActivityCmp> roomsByTime;   // for display

private:
    using UserMap = std::unordered_map<std::string, User>;

    vector<shared_ptr<Chatroom>> myRooms;
    stack<shared_ptr<Chatroom>> pinned_msg;



    bool matches(const RoomPtr& room,
        const std::string& qLow,
        const UserMap& users) const;

    struct Story {
        std::string id;
        std::string imagePath;
        std::string text;
        std::uint64_t createdAt;
        std::vector<std::string> viewedBy;
    };
    std::vector<Story> stories;

public:
    User();
    User(const string& userId, const string& firstName, const string& lastName,
        const string& phoneNum, const string& password);
    ~User();
    json toJson() const;
    static User fromJson(const json& j);
    string getUserId() const;
    string getFirstName() const;
    string getLastName() const;
    string getFullName() const;
    string getPhoneNum() const;
    string getPassword() const;
    contact createContact( const string& firstName,
        const string& lastName, const string& phoneNum )
      {
        contact c;
        c.userId = phoneNum;
        c.firstName = firstName;
        c.phoneNum = phoneNum;
        c.lastName = lastName;
        c.block = false;
        return c;
    }
    void setFirstName(const string& firstName);
    void setLastName(const string& lastName);
    void setPhoneNum(const string& phoneNum);
    void setPassword(const string& password);

    string getAboutDescription() const;
    string getProfilePhotoPath() const;
    bool getProfileVisibility() const;

    void setAboutDescription(const string& description);
    void setProfilePhoto(const string& photoPath);
    void setProfileVisibility(bool isVisible);

    unordered_map<string, contact> getContacts() const;



    bool searchContact(const string& phoneNum) const;
    void addContact(const contact& newcontact);
    void deleteContact(const string& phoneNum);
    nlohmann::json contactsToJson() const;
    void           contactsFromJson(const nlohmann::json& j);

    void pin_chatroom(stack<shared_ptr<Chatroom>>& pinned, vector<shared_ptr<Chatroom>>& room, const string& chatroom_id);
    void unpin_chatroom(stack<shared_ptr<Chatroom>>& pinned, vector<shared_ptr<Chatroom>>& room, const string& chatroom_id);

    void joinRoom(const shared_ptr<Chatroom>& room);

    void leaveRoom(string roomId);

    vector<User::RoomPtr>
        searchChats(const std::string& query, const UserMap& users) const;





    void addStory(const std::string& imagePath, const std::string& text);
    void removeStory(const std::string& storyId);
    std::vector<Story> getActiveStories() const;
    bool hasActiveStory() const;

};

#endif 