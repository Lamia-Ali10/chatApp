#include "Groupdescribtion.h"

#include "FileManager.h"
#include "Chatdata.h"
#include <QMessageBox>
#include <QInputDialog>
#include <QListWidgetItem>
#include <algorithm>
#include "Chatmanager.h"

Groupdescribtion::Groupdescribtion(const std::string& chatroomId,
    const std::string& currentUserId,
    QWidget* parent)
    : QDialog(parent)
    , m_chatroomId(chatroomId)
    , m_currentUserId(currentUserId)
{
    ui.setupUi(this);

    // Get the chatroom
    auto& rooms = Chatdata::getRooms();
    auto it = rooms.find(m_chatroomId);
    if (it != rooms.end()) {
        m_chatroom = it->second;
    }

    setupUI();
    refreshMembersList();
}

Groupdescribtion::~Groupdescribtion() = default;

void Groupdescribtion::setupUI()
{
    // Update group name and member count
    if (m_chatroom) {
        ui.groupNameLabel->setText(QString::fromStdString(m_chatroom->getChatRoomName()));
        ui.memberCountLabel->setText(QString("%1 participants").arg(m_chatroom->getUserIds().size()));
    }

    // Connect signals
    connect(ui.membersListWidget, &QListWidget::itemSelectionChanged,
        this, &Groupdescribtion::onMemberSelectionChanged);

    connect(ui.addMembersButton, &QPushButton::clicked,
        this, &Groupdescribtion::onAddMembersClicked);

    connect(ui.removeMembersButton, &QPushButton::clicked,
        this, &Groupdescribtion::onRemoveMembersClicked);
}

void Groupdescribtion::refreshMembersList()
{
    ui.membersListWidget->clear();

    // Get fresh room data from Chatdata
    auto& rooms = Chatdata::getRooms();
    auto roomIt = rooms.find(m_chatroomId);
    if (roomIt == rooms.end()) return;

    auto chatroom = roomIt->second;
    m_chatroom = chatroom; // Update our local pointer

    const auto& users = FileManager::instance().getUsers();
    const auto& memberIds = chatroom->getUserIds();

    for (const std::string& memberId : memberIds) {
        QString displayName = QString::fromStdString(memberId);

        // Get actual name if available
        auto userIt = users.find(memberId);
        if (userIt != users.end()) {
            displayName = QString::fromStdString(
                userIt->second.getFirstName() + " " + userIt->second.getLastName()
            );
        }

        // Add "(You)" for current user
        if (memberId == m_currentUserId) {
            displayName += " (You)";
        }

        QListWidgetItem* item = new QListWidgetItem(displayName);
        item->setData(Qt::UserRole, QString::fromStdString(memberId));

        // Disable selection for current user
        if (memberId == m_currentUserId) {
            item->setFlags(item->flags() & ~Qt::ItemIsSelectable);
            item->setForeground(QBrush(QColor(128, 128, 128)));
        }

        ui.membersListWidget->addItem(item);
    }

    // Update member count with fresh data
    ui.memberCountLabel->setText(QString("%1 participants").arg(memberIds.size()));

    // Update the group name in case it changed
    ui.groupNameLabel->setText(QString::fromStdString(chatroom->getChatRoomName()));
}

void Groupdescribtion::onMemberSelectionChanged()
{
    // Enable/disable remove button based on selection
    ui.removeMembersButton->setEnabled(ui.membersListWidget->selectedItems().count() > 0);
}

std::vector<std::string> Groupdescribtion::getSelectedMembers()
{
    std::vector<std::string> selected;
    QList<QListWidgetItem*> selectedItems = ui.membersListWidget->selectedItems();

    for (QListWidgetItem* item : selectedItems) {
        std::string userId = item->data(Qt::UserRole).toString().toStdString();
        selected.push_back(userId);
    }

    return selected;
}

void Groupdescribtion::onAddMembersClicked()
{
    if (!m_chatroom) {
        QMessageBox::critical(this, "Error", "Invalid chat room!");
        return;
    }

    const auto& allUsers = FileManager::instance().getUsers();
    const auto& currentMembers = m_chatroom->getUserIds();

    QStringList availableUsers;
    std::map<QString, std::string> nameToId;

    for (const auto& userPair : allUsers) {
        const std::string& userId = userPair.first;
        const User& user = userPair.second;

        if (std::find(currentMembers.begin(), currentMembers.end(), userId) == currentMembers.end()) {
            QString displayName = QString::fromStdString(user.getFirstName() + " " + user.getLastName());
            availableUsers << displayName;
            nameToId[displayName] = userId;
        }
    }

    if (availableUsers.isEmpty()) {
        QMessageBox::information(this, "Add Members", "No available users to add.");
        return;
    }

    bool ok;
    QString selected = QInputDialog::getItem(
        this,
        "Add Members",
        "Select a user to add:",
        availableUsers,
        0,
        false,
        &ok
    );

	if (ok && !selected.isEmpty()) {
		std::string userIdToAdd = nameToId[selected];
		Chatmanager manager;
		std::vector<std::string> userIds = { userIdToAdd };
		std::string action = "add";
		manager.editgroupchatt(m_chatroom, userIds, action);
		refreshMembersList();
		QMessageBox::information(this, "Success", "Member added successfully.");
	}
       
}

void Groupdescribtion::onRemoveMembersClicked()
{
    if (!m_chatroom) return;

    std::vector<std::string> selectedIds = getSelectedMembers();

    if (selectedIds.empty()) {
        return;
    }

    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "Remove Members",
        QString("Remove %1 selected member(s) from the group?").arg(selectedIds.size()),
        QMessageBox::Yes | QMessageBox::No
    );

    if (reply == QMessageBox::Yes) {
        Chatmanager manager;
        std::string action = "remove";

        manager.editgroupchatt(m_chatroom, selectedIds, action);

        refreshMembersList();
        QMessageBox::information(this, "Success", "Member(s) removed successfully.");
    }
}