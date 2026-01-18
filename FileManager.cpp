

#include "FileManager.h"
#include "Chatdata.h"          
#include <fstream>
#include <stack>
#include <algorithm>
#include <iostream>
#include <set>               
#include <unordered_map>
#include <random>
#include <chrono>
#include <sys/types.h>
#include <cerrno>
#include <cstring>
#include <ctime>
#include <cstdint>



 
#ifdef _WIN32
#include <direct.h>
static inline bool ensureUsersDir() {
    int result = _mkdir("users");
    return (result == 0 || errno == EEXIST); // Success if created or already exists
}
#else
#include <sys/stat.h>
#include <sys/types.h>
static inline void ensureUsersDir() { ::mkdir("users", 0755); }
#endif

using nlohmann::json;
typedef std::unordered_map<std::string, std::shared_ptr<Chatroom> > RoomMap;

FileManager& FileManager::instance()
{
    static FileManager fm("users.json");
    return fm;
}

FileManager::FileManager(const std::string& path)
    : usersFilePath_(path)
{
    if (!userFileExists()) {
        std::ofstream f(usersFilePath_);   // create an empty file
    }
}

bool FileManager::saveUsers(const UserMap& users)
{
    try {
        // First, load existing data to preserve stories
        json existingUsers;
        std::ifstream inFile(usersFilePath_.c_str());
        if (inFile) {
            existingUsers = json::parse(inFile, nullptr, false);
            inFile.close();
        }

        json usersJson = json::array();
        for (UserMap::const_iterator it = users.begin(); it != users.end(); ++it) {
            json userJson = it->second.toJson();

            // Preserve existing stories if any
            if (!existingUsers.is_null() && existingUsers.is_array()) {
                // Find this user in existing data
                for (const auto& existingUser : existingUsers) {
                    if (existingUser["phoneNum"] == it->first) {
                        // Copy stories if they exist
                        if (existingUser.contains("stories")) {
                            userJson["stories"] = existingUser["stories"];
                        }
                        break;
                    }
                }
            }

            usersJson.push_back(userJson);
        }

        std::ofstream file(usersFilePath_.c_str(), std::ios::trunc);
        if (!file) return false;

        file << usersJson.dump(4);
        return true;
    }
    catch (...) { return false; }
}
bool FileManager::loadUsers(UserMap& users)
{
    try {
        users.clear();
        std::ifstream file(usersFilePath_.c_str());
        if (!file) return false;

        json usersJson = json::parse(file);
        for (json::const_iterator it = usersJson.begin(); it != usersJson.end(); ++it) {
            User u = User::fromJson(*it);
            users[u.getPhoneNum()] = u;
        }
        return true;
    }
    catch (...) { return false; }
}

bool FileManager::userFileExists() const
{
    std::ifstream f(usersFilePath_.c_str());
    return f.good();
}

bool FileManager::saveUserState(const User& user)
{
    json j;
    j["contacts"] = user.contactsToJson();

    j["rooms"] = json::array();
    for (std::set<User::RoomPtr>::const_iterator it = user.roomsByTime.begin();
        it != user.roomsByTime.end(); ++it)
        j["rooms"].push_back((*it)->getChatRoomID());

    j["pinned"] = json::array();
    {
        std::stack<User::RoomPtr> temp = user.pinned_msg;  
        std::vector<std::string>  vec;
        while (!temp.empty()) {
            vec.push_back(temp.top()->getChatRoomID());
            temp.pop();
        }
        std::reverse(vec.begin(), vec.end());
        j["pinned"] = vec;
    }

    ensureUsersDir();
    std::ofstream out(makeUserFile(user.getPhoneNum()).c_str(), std::ios::trunc);
    if (!out) return false;

    out << j.dump(4);
    return true;
}

bool FileManager::loadUserState(User& user, Chatdata& data)
{
    std::ifstream in(makeUserFile(user.getPhoneNum()).c_str());
    if (!in) return false;

    json j = json::parse(in);

    if (j.contains("contacts"))
        user.contactsFromJson(j["contacts"]);

    user.roomsByTime.clear();
    user.myRooms.clear();
    if (j.contains("rooms")) {
        RoomMap& m = data.getRooms();
        for (json::const_iterator it = j["rooms"].begin(); it != j["rooms"].end(); ++it) {
            std::string id = *it;
            RoomMap::iterator rm = m.find(id);
            if (rm != m.end()) {
                user.roomsByTime.insert(rm->second);
                user.myRooms.push_back(rm->second);
            }
        }
    }

    user.pinned_msg = {};
    if (j.contains("pinned")) {
        RoomMap& m = data.getRooms();
        for (json::const_iterator it = j["pinned"].begin(); it != j["pinned"].end(); ++it) {
            std::string id = *it;
            RoomMap::iterator rm = m.find(id);
            if (rm != m.end())
                user.pinned_msg.push(rm->second);
        }
    }
    return true;
}


bool FileManager::saveContacts(const UserMap& users)
{
    for (UserMap::const_iterator it = users.begin(); it != users.end(); ++it)
        if (!saveUserState(it->second)) return false;
    return true;
}

bool FileManager::loadContacts(UserMap& users, Chatdata& rooms)
{
    for (UserMap::iterator it = users.begin(); it != users.end(); ++it)
        loadUserState(it->second, rooms);
    return true;
}


std::string FileManager::makeUserFile(const std::string& phone)
{
    std::string basePath = "."; 
    std::string dirPath = basePath + "/users";

    if (!ensureUsersDir()) {
        std::cerr << "Failed to create users directory: " << dirPath << std::endl;
    }

    return dirPath + "/user_" + phone + ".json";
}
std::string FileManager::makeContactsFile(const std::string& phone)
{
    ensureUsersDir();
    return std::string("users/contacts_") + phone + ".json";
}


namespace {
    inline std::uint64_t nowEpochSec() {
        return static_cast<std::uint64_t>(std::time(nullptr));  // Added missing >
    }

    
        inline std::string genId() {
        std::mt19937_64 rng{ std::random_device{}() };
        return std::to_string(nowEpochSec()) + "_" + std::to_string(rng());
    }

    inline bool loadUsersJson(const std::string& path, nlohmann::json& arr) {
        std::ifstream in(path.c_str());
        if (!in) {
            arr = nlohmann::json::array();
            return true;
        }
        arr = nlohmann::json::parse(in, nullptr, false);
        if (arr.is_discarded()) return false;
        if (!arr.is_array()) arr = nlohmann::json::array();
        return true;
    }

    inline int findUserIndexByPhone(const nlohmann::json& arr, const std::string& phone) {
        for (nlohmann::json::size_type i = 0; i < arr.size(); ++i) {
            const auto& u = arr[i];
            const std::string phoneNum = u.value("phoneNum", "");
            const std::string userId = u.value("userId", "");
            if (phoneNum == phone || userId == phone)
                return static_cast<int>(i);
        }
        return -1;
    }
}


bool FileManager::addStoryToUser(const std::string& phone,
    const std::string& imagePath,
    const std::string& text)
{
    nlohmann::json usersArr;
    if (!loadUsersJson(usersFilePath_, usersArr)) return false;

    const int idx = findUserIndexByPhone(usersArr, phone);
    if (idx < 0) return false;

    nlohmann::json& u = usersArr[idx];
    if (!u.contains("stories") || !u["stories"].is_array())
        u["stories"] = nlohmann::json::array();

    nlohmann::json story;
    story["id"] = genId();
    story["imagePath"] = imagePath;
    story["text"] = text;
    story["createdAt"] = nowEpochSec();

    u["stories"].push_back(std::move(story));

    std::ofstream out(usersFilePath_.c_str(), std::ios::trunc);
    if (!out) return false;
    out << usersArr.dump(4);
    return true;
}


bool FileManager::removeStoryFromUser(const std::string& phone, const std::string& storyId)
{
    nlohmann::json arr;
    if (!loadUsersJson(usersFilePath_, arr)) return false;

    
        int idx = findUserIndexByPhone(arr, phone);
    if (idx < 0) return false;

    auto& u = arr[idx];
    if (!u.contains("stories") || !u["stories"].is_array()) return false;

    auto& st = u["stories"];
    bool removed = false;
    for (nlohmann::json::size_type i = 0; i < st.size(); ) {
        if (st[i].value("id", std::string()) == storyId) {
            st.erase(st.begin() + static_cast<nlohmann::json::difference_type>(i));
            removed = true;
        }
        else {
            ++i;
        }
    }
    if (!removed) return false;

    std::ofstream out(usersFilePath_.c_str(), std::ios::trunc);
    if (!out) return false;
    out << arr.dump(4);
    return true;
}

std::vector<FileManager::StoryDTO> FileManager::getStoriesForUser(const std::string& phone) const 

{
    nlohmann::json arr;
    if (!loadUsersJson(usersFilePath_, arr)) return {};

        int idx = findUserIndexByPhone(arr, phone);
    if (idx < 0) return {};

    const auto& u = arr[idx];
    std::vector<StoryDTO> out;
    if (u.contains("stories") && u["stories"].is_array()) {
        for (const auto& s : u["stories"]) {
            StoryDTO dto;
            dto.id = s.value("id", "");
            dto.imagePath = s.value("imagePath", "");
            dto.text = s.value("text", "");
            dto.createdAt = s.value<std::uint64_t>("createdAt", 0);
            out.push_back(std::move(dto));
        }
    }
    return out;
}

size_t FileManager::purgeExpiredStories(const std::string& phone, int hours)
{
    nlohmann::json arr;
    if (!loadUsersJson(usersFilePath_, arr)) return 0;

    int idx = findUserIndexByPhone(arr, phone);
    if (idx < 0) return 0;

    auto& u = arr[idx];
    if (!u.contains("stories") || !u["stories"].is_array()) return 0;

    auto& stories = u["stories"];
    size_t removedCount = 0;

    // Current time in epoch seconds
    std::uint64_t currentTime = nowEpochSec();
    std::uint64_t expirationTime = static_cast<std::uint64_t>(hours) * 3600; // hours to seconds

    // Remove expired stories
    for (auto it = stories.begin(); it != stories.end(); ) {
        std::uint64_t storyTime = (*it).value<std::uint64_t>("createdAt", 0);
        if (currentTime - storyTime > expirationTime) {
            it = stories.erase(it);
            ++removedCount;
        }
        else {
            ++it;
        }
    }

    // Save if any stories were removed
    if (removedCount > 0) {
        std::ofstream out(usersFilePath_.c_str(), std::ios::trunc);
        if (!out) return 0;
        out << arr.dump(4);
    }

    return removedCount;
}




size_t FileManager::purgeExpiredStoriesAll(int hours)
{
    nlohmann::json arr;
    if (!loadUsersJson(usersFilePath_, arr)) return 0;

    size_t totalRemoved = 0;
    std::uint64_t currentTime = nowEpochSec();
    std::uint64_t expirationTime = static_cast<std::uint64_t>(hours) * 3600;

    // Process all users
    for (auto& u : arr) {
        if (!u.contains("stories") || !u["stories"].is_array()) continue;

        auto& stories = u["stories"];

        // Remove expired stories for this user
        for (auto it = stories.begin(); it != stories.end(); ) {
            std::uint64_t storyTime = (*it).value<std::uint64_t>("createdAt", 0);
            if (currentTime - storyTime > expirationTime) {
                it = stories.erase(it);
                ++totalRemoved;
            }
            else {
                ++it;
            }
        }
    }

    // Save if any stories were removed
    if (totalRemoved > 0) {
        std::ofstream out(usersFilePath_.c_str(), std::ios::trunc);
        if (!out) return 0;
        out << arr.dump(4);
    }

    return totalRemoved;
}



bool FileManager::markStoryAsViewed(const std::string& storyOwnerPhone,
    const std::string& storyId,
    const std::string& viewerPhone)
{
    nlohmann::json arr;
    if (!loadUsersJson(usersFilePath_, arr)) return false;

    int idx = findUserIndexByPhone(arr, storyOwnerPhone);
    if (idx < 0) return false;

    auto& u = arr[idx];
    if (!u.contains("stories") || !u["stories"].is_array()) return false;

    auto& stories = u["stories"];
    bool found = false;

    for (auto& story : stories) {
        if (story.value("id", "") == storyId) {
            if (!story.contains("viewedBy")) {
                story["viewedBy"] = nlohmann::json::array();
            }

            // Check if already viewed
            auto& viewers = story["viewedBy"];
            bool alreadyViewed = false;
            for (const auto& viewer : viewers) {
                if (viewer == viewerPhone) {
                    alreadyViewed = true;
                    break;
                }
            }

            if (!alreadyViewed) {
                viewers.push_back(viewerPhone);
                found = true;
            }
            break;
        }
    }

    if (found) {
        std::ofstream out(usersFilePath_.c_str(), std::ios::trunc);
        if (!out) return false;
        out << arr.dump(4);
    }

    return found;
}


std::vector<std::pair<std::string, std::vector<FileManager::StoryDTO>>>
FileManager::getContactsStories(const std::string& userPhone, int hoursLimit) const
{
    std::vector<std::pair<std::string, std::vector<StoryDTO>>> result;

    // First get user's contacts
    UserMap::const_iterator userIt = users_.find(userPhone);
    if (userIt == users_.end()) return result;

    const auto& contacts = userIt->second.getContacts();

    nlohmann::json arr;
    if (!loadUsersJson(usersFilePath_, arr)) return result;

    std::uint64_t currentTime = nowEpochSec();
    std::uint64_t expirationTime = static_cast<std::uint64_t>(hoursLimit) * 3600;

    // Check stories for each contact
    for (const auto& contactPair : contacts) {
        const std::string& contactPhone = contactPair.first;

        int idx = findUserIndexByPhone(arr, contactPhone);
        if (idx < 0) continue;

        const auto& u = arr[idx];
        if (!u.contains("stories") || !u["stories"].is_array()) continue;

        std::vector<StoryDTO> activeStories;

        for (const auto& s : u["stories"]) {
            std::uint64_t storyTime = s.value<std::uint64_t>("createdAt", 0);
            if (currentTime - storyTime <= expirationTime) {
                StoryDTO dto;
                dto.id = s.value("id", "");
                dto.imagePath = s.value("imagePath", "");
                dto.text = s.value("text", "");
                dto.createdAt = storyTime;
                activeStories.push_back(dto);
            }
        }

        if (!activeStories.empty()) {
            result.push_back({ contactPhone, activeStories });
        }
    }

    return result;
}