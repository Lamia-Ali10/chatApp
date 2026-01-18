#include "add_newGroup.h"
#include <QMessageBox>

add_newGroup::add_newGroup(QWidget* parent)
    : QWidget(parent)
{
    ui.setupUi(this);

    connect(ui.add_member, &QPushButton::clicked,
        this, &add_newGroup::select_members);   

    connect(ui.Create, &QPushButton::clicked,
        this, &add_newGroup::on_create_group_button_clicked);
}

add_newGroup::~add_newGroup()
{
}

void add_newGroup::create_group(const std::string& name,
    const std::vector<std::string>& userIds,
    const std::string& creatorId)
{
    Chatmanager chatManager;
    Chatmanager::RoomPtr roomPtr = chatManager.createGroupChat(name, userIds, creatorId);

    if (!roomPtr) {
        QMessageBox::warning(this, "Error", "Failed to create group chat");
        return;
    }

    auto& users = FileManager::instance().getUsers();

    for (const auto& userId : userIds) {
        auto it = users.find(userId);
        if (it != users.end()) {
            it->second.joinRoom(roomPtr);
        }
    }

    auto creatorIt = users.find(creatorId);
    if (creatorIt != users.end()) {
        creatorIt->second.joinRoom(roomPtr);
    }

    for (const auto& userId : userIds) {
        auto it = users.find(userId);
        if (it != users.end()) {
            FileManager::instance().saveUserState(it->second);
        }
    }

    if (creatorIt != users.end()) {
        FileManager::instance().saveUserState(creatorIt->second);
    }

    Chatdata::saveToFile("chatrooms.txt");

    QMessageBox::information(this, "Success", "Group created successfully!");
}

void add_newGroup::on_create_group_button_clicked()
{
    std::string groupName = ui.group_n->text().toStdString();

    if (groupName.empty()) {
        QMessageBox::warning(this, "Error", "Please enter a group name");
        return;
    }

    if (selectedUserIds.empty()) {
        QMessageBox::warning(this, "Error", "Please add at least one member");
        return;
    }

    auto& users = FileManager::instance().getUsers();
    auto userIt = users.find(m_currentUserPhone);

    if (userIt == users.end()) {
        QMessageBox::warning(this, "Error", "Current user not found");
        return;
    }

    std::string creatorId = userIt->second.getPhoneNum();

    create_group(groupName, selectedUserIds, creatorId);

    this->close();
}

void add_newGroup::select_members()
{
    string user_phone = ui.member_phone->text().toStdString();

    if (user_phone.empty()) {
        QMessageBox::warning(this, "Error", "Please enter a phone number");
        return;
    }

    auto& users = FileManager::instance().getUsers();
    if (users.find(user_phone) == users.end()) {
        QMessageBox::warning(this, "Error", "User not found");
        return;
    }

    if (std::find(selectedUserIds.begin(), selectedUserIds.end(), user_phone) != selectedUserIds.end()) {
        QMessageBox::warning(this, "Error", "User already added to group");
        return;
    }

    selectedUserIds.push_back(user_phone);

    

    ui.member_phone->clear();

    QMessageBox::information(this, "Success", "Member added to group");
}