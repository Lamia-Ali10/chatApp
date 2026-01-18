#include "User.h"
#include <unordered_map>
#include <algorithm>
#include <string>
using namespace std;
User::User() {
    profile.visibility = false;
}

User::User(const string& userId, const string& firstName, const string& lastName,
    const string& phoneNum, const string& password) {
    this->userId = userId;
    this->firstName = firstName;
    this->lastName = lastName;
    this->phoneNum = phoneNum;
    this->passwordHash = password;
    profile.visibility = false;


}
json User::toJson() const {
    json userJson;

    userJson["userId"] = userId;
    userJson["firstName"] = firstName;
    userJson["lastName"] = lastName;
    userJson["phoneNum"] = phoneNum;
    userJson["passwordHash"] = passwordHash;

    json profileJson;
    profileJson["aboutDescription"] = profile.aboutDescription;
    profileJson["photoPath"] = profile.photoPath;
    profileJson["visibility"] = profile.visibility;

    userJson["profile"] = profileJson;

    return userJson;
}

void User::contactsFromJson(const json& arr)
{
    contacts.clear();
    for (const auto& jc : arr)
    {
        contact c;
        c.userId = jc.at("userId").get<std::string>();
        c.firstName = jc.at("firstName").get<std::string>();
        c.lastName = jc.at("lastName").get<std::string>();
        c.phoneNum = jc.at("phoneNum").get<std::string>();
        c.block = jc.at("block").get<bool>();
        contacts[c.phoneNum] = c;
    }
}

json User::contactsToJson() const
{

    json arr = json::array();
    for (const auto& p : contacts)
    {
        const std::string& phone = p.first;
        const contact& c = p.second;

        json jc;
        jc["userId"] = c.userId;
        jc["firstName"] = c.firstName;
        jc["lastName"] = c.lastName;
        jc["phoneNum"] = c.phoneNum;
        jc["block"] = c.block;
        arr.push_back(jc);
    }
    return arr;
}


User User::fromJson(const json& j) {
    User user;

    user.userId = j["userId"];
    user.firstName = j["firstName"];
    user.lastName = j["lastName"];
    user.phoneNum = j["phoneNum"];
    user.passwordHash = j["passwordHash"];

    const auto& profileJson = j["profile"];
    user.profile.aboutDescription = profileJson["aboutDescription"];
    user.profile.photoPath = profileJson["photoPath"];
    user.profile.visibility = profileJson["visibility"];

    return user;
}


User::~User() {
}

string User::getUserId() const {
    return userId;
}

string User::getFirstName() const {
    return firstName;
}

string User::getLastName() const {
    return lastName;
}

string User::getFullName() const {
    return firstName + " " + lastName;
}

string User::getPhoneNum() const {
    return phoneNum;
}

string User::getPassword() const {
    return passwordHash;
}

void User::setFirstName(const string& firstName) {
    this->firstName = firstName;
}

void User::setLastName(const string& lastName) {
    this->lastName = lastName;
}

void User::setPhoneNum(const string& phoneNum) {
    this->phoneNum = phoneNum;
}

void User::setPassword(const string& password) {
    this->passwordHash = password;
}

string User::getAboutDescription() const {
    return profile.aboutDescription;
}

string User::getProfilePhotoPath() const {
    return profile.photoPath;
}

bool User::getProfileVisibility() const {
    return profile.visibility;
}

void User::setAboutDescription(const string& description) {
    profile.aboutDescription = description;
}

void User::setProfilePhoto(const string& photoPath) {
    profile.photoPath = photoPath;
}

void User::setProfileVisibility(bool isVisible) {
    profile.visibility = isVisible;
}

unordered_map<string, User::contact> User::getContacts() const {
    return contacts;
}

bool User::searchContact(const string& phoneNum) const {
    auto it = contacts.find(phoneNum);
    if (it != contacts.end()) {
        return true;
    }
    else
        return false;
}

// To:

void User::addContact(const User::contact& newContact) {

    if (contacts.find(newContact.phoneNum) == contacts.end()) {
        contacts.insert({ newContact.phoneNum, newContact });
    }
    else {
        cout << "contact already saved. updating existing contact information\n";
        contacts[newContact.phoneNum] = newContact;
    }


}
void User::deleteContact(const std::string& phoneNum)
{
    size_t removed = contacts.erase(phoneNum);

    if (removed)
        std::cout << "Contact with phone number '" << phoneNum
        << "' deleted successfully.\n";
    else
        std::cout << "Contact with phone number '" << phoneNum
        << "' not found. Cannot delete.\n";
}



void User::joinRoom(const shared_ptr<Chatroom>& room) {
    // First remove any existing room with the same ID
    for (auto it = myRooms.begin(); it != myRooms.end();) {
        if ((*it)->getChatRoomID() == room->getChatRoomID()) {
            it = myRooms.erase(it);
        }
        else {
            ++it;
        }
    }

    // Also remove from roomsByTime
    for (auto it = roomsByTime.begin(); it != roomsByTime.end();) {
        if ((*it)->getChatRoomID() == room->getChatRoomID()) {
            roomsByTime.erase(it++);
        }
        else {
            ++it;
        }
    }

    // Now add the room
    myRooms.push_back(room);
    roomsByTime.insert(room);
}

void User::leaveRoom(string roomId)
{
    auto it = remove_if(myRooms.begin(), myRooms.end(),
        [roomId](const auto& p)
        { return p->getChatRoomID() == roomId; });

    myRooms.erase(it, myRooms.end());
}
void User::pin_chatroom(stack<shared_ptr<Chatroom>>& pinned, vector<shared_ptr<Chatroom>>& room, const string& chatroom_id)
{
    auto it = find_if(room.begin(), room.end(),
        [chatroom_id](const auto& p)
        { return p->getChatRoomID() == chatroom_id; });
    if (it != room.end()) {
        pinned.push(*it);
        room.erase(it);

    }
    else {
        cout << "Chatroom not found.\n";
    }
}
void User::unpin_chatroom(std::stack<std::shared_ptr<Chatroom>>& pinned,
    std::vector<std::shared_ptr<Chatroom>>& rooms,
    const std::string& chatroom_id)
{
    if (pinned.empty()) {
        std::cout << "No pinned chat-rooms to unpin.\n";
        return;
    }

    std::stack<std::shared_ptr<Chatroom>> temp;
    bool found = false;

    while (!pinned.empty()) {
        auto top = pinned.top();
        if (top->getChatRoomID() == chatroom_id) {
            found = true;
            rooms.push_back(top);
            pinned.pop();
            break;
        }
        temp.push(top);
        pinned.pop();
    }

    while (!temp.empty()) {
        pinned.push(temp.top());
        temp.pop();
    }

    if (!found) {
        std::cout << "Chat-room '" << chatroom_id << "' not pinned.\n";
    }
}




bool User::matches(const RoomPtr& room,
    const std::string& qLow,
    const UserMap& users) const
{
    std::string name = toLower(room->getChatRoomName());
    if (name.rfind(qLow, 0) == 0)
        return true;

    if (name.find(qLow) != std::string::npos)
        return true;

    for (const std::string& uid : room->getUserIds()) {
        auto it = users.find(uid);
        if (it == users.end()) continue;

        std::string full = toLower(it->second.getFullName());
        if (full.rfind(qLow, 0) == 0)  return true;
        if (full.find(qLow) != std::string::npos) return true;
    }
    return false;
}

std::vector<User::RoomPtr>
User::searchChats(const std::string& query,
    const UserMap& users) const
{
    std::string qLow = toLower(query);
    std::vector<RoomPtr> result;

    for (const auto& r : roomsByTime)
        if (matches(r, qLow, users))
            result.push_back(r);

    return result;
}


std::string User::toLower(std::string s)
{
    std::transform(s.begin(), s.end(), s.begin(),
        [](unsigned char c) { return std::tolower(c); });
    return s;
}
