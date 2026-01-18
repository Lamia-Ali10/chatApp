#pragma once
#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <string>
#include <unordered_map>
#include "User.h"
#include "chatdata.h"
#include "json.hpp"
#include <fstream>

class FileManager
{
    friend class Chatmanager;

public:
    struct StoryDTO {
        std::string id;
        std::string imagePath;
        std::string text;
        std::uint64_t createdAt = 0;
        std::vector<std::string> viewedBy;  // Track viewers
    };
    using UserMap = std::unordered_map<std::string, User>;

    static FileManager& instance();

    bool saveUsers(const UserMap& users);
    bool loadUsers(UserMap& users);

    bool saveUserState(const User& user);
    bool loadUserState(User& user, Chatdata& data);

    bool saveContacts(const UserMap& users);
    bool loadContacts(UserMap& users, Chatdata& rooms);

    bool userFileExists() const;

    UserMap& getUsers() { return users_; }
    const UserMap& getUsers() const { return users_; }



    bool addStoryToUser(const std::string& phone, const std::string& imagePath, const std::string& text);
    bool removeStoryFromUser(const std::string& phone, const std::string& storyId);
    std::vector<StoryDTO> getStoriesForUser(const std::string& phone) const;


    size_t purgeExpiredStories(const std::string& phone, int hours = 24);
    size_t purgeExpiredStoriesAll(int hours = 24);
	bool markStoryAsViewed(const std::string& storyOwnerPhone,
		const std::string& storyId,
		const std::string& viewerPhone);
    std::vector<std::pair<std::string, std::vector<StoryDTO>>>
        getContactsStories(const std::string& userPhone, int hoursLimit = 24) const;

    // Optional: Check if user has active story
    bool hasActiveStory(const std::string& phone, int hoursLimit = 24) const;

private:
    explicit FileManager(const std::string& usersFile = "users.json");
    ~FileManager() = default;
    FileManager(const FileManager&) = delete;
    FileManager& operator=(const FileManager&) = delete;



   

    static std::string makeUserFile(const std::string& phone);
    static std::string makeContactsFile(const std::string& phone);

    UserMap     users_;
    std::string usersFilePath_;
};

#endif 