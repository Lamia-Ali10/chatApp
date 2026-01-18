#include "profiledescription.h"
#include "User.h"
#include "FileManager.h"
#include "QtWidgetsApplication4.h" // Include the main window header
#include <QMessageBox>
#include <QDebug>
#include <QPixmap>
#include <QPainter>
#include <QPainterPath>
#include <qregularexpression>


profiledescription::profiledescription(QWidget* parent)
    : QDialog(parent), m_mainWindow(nullptr)
{
    ui.setupUi(this);
    setWindowTitle("Contact Profile");
}

profiledescription::~profiledescription()
{
}

void profiledescription::load_contacts(
    const std::string& firstName,
    const std::string& lastName,
    const std::string& phoneNum,
    const std::string& aboutDescription
   )
{
    m_contactPhone = phoneNum;
    auto& users = FileManager::instance().getUsers(); 

	auto photopath = users[phoneNum].getProfilePhotoPath();
    ui.name->setText(QString::fromStdString(firstName + " " + lastName));
    ui.phonenum->setText(QString::fromStdString(phoneNum));
    ui.bio->setText(QString::fromStdString(aboutDescription));

    QPixmap pixmap;
    if (!photopath.empty()) {
        pixmap = QPixmap(QString::fromStdString(photopath));
    }
    if (photopath.empty() || pixmap.isNull()) {
        pixmap = QPixmap("C:/Users/dell/Downloads/defaultpfp.png");
        if (pixmap.isNull()) {
            ui.p_photo->setText("No Image");
            return;
        }
    }
    setCircularPhoto(pixmap);


}

void profiledescription::on_openChat_clicked()
{
    if (m_currentUserPhone.empty() || m_contactPhone.empty() || !m_mainWindow) {
        QMessageBox::warning(this, "Error", "Missing information to start chat");
        return;
    }

    // Get the users map
    auto& users = FileManager::instance().getUsers();

    // Verify both users exist
    if (users.find(m_currentUserPhone) == users.end() ||
        users.find(m_contactPhone) == users.end()) {
        QMessageBox::warning(this, "Error", "One or both users not found");
        return;
    }

    std::shared_ptr<Chatroom> directChatRoom = nullptr;

    // Get all rooms for current user
    auto rooms = m_chatManager.viewChatrooms(m_currentUserPhone);


    for (const auto& room : rooms) {
        // Check if it's a direct chat
        if (room->getChatRoomType() == "direct_chat" || room->getChatRoomType() == "one_to_one") {
            const auto& userIds = room->getUserIds();

            if (userIds.size() == 2) {
                auto& usersMap = FileManager::instance().getUsers();
                auto contactIt = usersMap.find(m_contactPhone);
                std::string contactUserId = "";

                if (contactIt != usersMap.end()) {
                    contactUserId = contactIt->second.getUserId();
                }

                // Check if either the phone number or user ID is in the chat
                bool hasContact = false;
                for (const auto& userId : userIds) {
                    if (userId == m_contactPhone || userId == contactUserId) {
                        hasContact = true;
                        break;
                    }
                }

                // Also make sure current user is in the chat
                bool hasCurrentUser = false;
                for (const auto& userId : userIds) {
                    if (userId == m_currentUserPhone ||
                        (usersMap.find(m_currentUserPhone) != usersMap.end() &&
                            userId == usersMap[m_currentUserPhone].getUserId())) {
                        hasCurrentUser = true;
                        break;
                    }
                }

                // If both users are in this chat, it's the one we want
                if (hasContact && hasCurrentUser) {
                    directChatRoom = room;
                    break;
                }
            }
        }
    }

    // If no direct chat exists, create one
    if (!directChatRoom) {
        Chatroom newRoom;
        newRoom.setChatRoomType("one_to_one");

        // Set name as the contact's name
        auto contactIt = users.find(m_contactPhone);
        if (contactIt != users.end()) {
            newRoom.setChatRoomName(contactIt->second.getFullName());
        }
        else {
            newRoom.setChatRoomName("one_to_one");
        }

        // Add both users
        newRoom.addUserId(users[m_currentUserPhone].getUserId());
        newRoom.addUserId(users[m_contactPhone].getUserId());

        // Create the room
        directChatRoom = m_chatManager.addChatRoom(newRoom);

        users[m_currentUserPhone].joinRoom(directChatRoom);
        users[m_contactPhone].joinRoom(directChatRoom);

    }

    if (directChatRoom) {
        this->accept();

        // Open the chat in the main window
        m_mainWindow->openChatRoom(directChatRoom->getChatRoomID());
    }
}


void profiledescription::setCircularPhoto(const QPixmap& pixmap)
{
    if (pixmap.isNull()) {
        ui.p_photo->setText("No Image");
        ui.p_photo->setAlignment(Qt::AlignCenter);
        return;
    }

    int size = ui.p_photo->width(); // Should be 120x120 from UI
    QPixmap scaled = pixmap.scaled(size, size, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);

    // Crop to square
    if (scaled.width() > size || scaled.height() > size) {
        int x = (scaled.width() - size) / 2;
        int y = (scaled.height() - size) / 2;
        scaled = scaled.copy(x, y, size, size);
    }

    QPixmap rounded(size, size);
    rounded.fill(Qt::transparent);

    QPainter painter(&rounded);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);

    QPainterPath path;
    path.addEllipse(0, 0, size, size);
    painter.setClipPath(path);

    painter.drawPixmap(0, 0, scaled);
    painter.end();

    ui.p_photo->setPixmap(rounded);
}
