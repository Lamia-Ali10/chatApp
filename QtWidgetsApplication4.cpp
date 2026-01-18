#include "QtWidgetsApplication4.h" // Full header include
#include "ui_QtWidgetsApplication4.h"
#include "trial2.h"
#include "ui_trial2.h"
#include "edit_profile.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>
#include <QInputDialog>
#include <QMenu>
#include <QAction>
#include <QListWidgetItem>
#include <QDebug>
#include <QFont>
#include <Qtimer>
#include <QDateTime>
#include <QLineEdit>
#include <QStackedWidget>
#include "story.h"

QtWidgetsApplication4::QtWidgetsApplication4(QWidget* parent)
    : QMainWindow(parent),
    ui(new Ui::QtWidgetsApplication4Class),
    messagesWidget(new trial2(this))
{
    ui->setupUi(this);

    connect(ui->chatRoomList, &QListWidget::itemClicked,
        this, &QtWidgetsApplication4::onChatRoomItemClicked);

    connect(ui->newChatButton, &QPushButton::clicked,
        this, &QtWidgetsApplication4::onNewChatButtonClicked);

    connect(messagesWidget, &trial2::messageAdded,
        this, &QtWidgetsApplication4::onMessageAdded);

    connect(ui->searchBar, &QLineEdit::textChanged,
        this, &QtWidgetsApplication4::onSearchTextChanged);

    connect(ui->searchBar, &QLineEdit::returnPressed,
        this, &QtWidgetsApplication4::performSearch);
    ui->stackedWidget->addWidget(messagesWidget);

    if (!currentuser.empty()) {
        loadChatRooms();
    }
}

QtWidgetsApplication4::~QtWidgetsApplication4()
{
    delete ui;
}


void QtWidgetsApplication4::setCurrentUser(const QString& phone)
{
    currentuser = phone.toStdString();   
    loadChatRooms();                    
}

void QtWidgetsApplication4::loadChatRooms()
{
    ui->chatRoomList->clear();

    /* 1. rooms that belong to this user */
    std::vector<Chatmanager::RoomPtr> rooms =
        chatManager.viewChatrooms(currentuser);

    const auto& usersMap = FileManager::instance().getUsers();
    auto userIt = usersMap.find(currentuser);
    if (userIt == usersMap.end()) return;
    const auto& contacts = userIt->second.getContacts();

    for (const auto& roomPtr : rooms)
    {

        const Chatroom& room = *roomPtr;
        QString displayName;
		qDebug()<< QString::fromStdString(room.getChatRoomType());
        if (room.getChatRoomType() == "one_to_one" || room.getChatRoomType() == "direct_chat"
            ) {
            std::string otherPhone;
            qDebug() << "Room u7777777777777777sers:";

            for (const std::string& uid : room.getUserIds())
                if (uid != currentuser) { otherPhone = uid; break; }

            auto cIt = contacts.find(otherPhone);
            if (cIt != contacts.end()) {
                displayName = QString::fromStdString(
                    cIt->second.firstName + " " + cIt->second.lastName);
            }
            else
                displayName = QString::fromStdString(otherPhone);
        }
        else {
            displayName = QString::fromStdString(room.getChatRoomName());
                        qDebug() << "Room u7777777777777777sers:";


        }

        QListWidgetItem* item = new QListWidgetItem();
        QWidget* panel = new QWidget();
        QHBoxLayout* lay = new QHBoxLayout(panel);
        lay->setContentsMargins(10, 8, 10, 8);

        QLabel* avatarLabel = new QLabel();
        avatarLabel->setFixedSize(40, 40);
        avatarLabel->setStyleSheet("background-color: #3498db; border-radius: 20px; color: white; font-weight: bold;");

        if (room.getChatRoomType() == "group_chat") {
            avatarLabel->setText("G");
        }
        else {
            avatarLabel->setText(displayName.left(1).toUpper());
        }
        avatarLabel->setAlignment(Qt::AlignCenter);

        // Content layout
        QVBoxLayout* contentLayout = new QVBoxLayout();
        contentLayout->setSpacing(2);
        contentLayout->setContentsMargins(0, 0, 0, 0);

        // Header row with name and time
        QHBoxLayout* headerLayout = new QHBoxLayout();
        QLabel* nameLabel = new QLabel(displayName);
        QFont nameFont = nameLabel->font();
        nameFont.setBold(true);
        nameLabel->setFont(nameFont);

        // Time label
        QLabel* timeLabel = new QLabel();
        timeLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        timeLabel->setStyleSheet("color: #777; font-size: 11px;");


        headerLayout->addWidget(nameLabel, 1);
        headerLayout->addWidget(timeLabel);

        QLabel* previewLabel = new QLabel("No messages yet");
        previewLabel->setStyleSheet("color: #666;");

        if (!room.getMessageIds().empty()) {
            std::string lastMsgId = room.getMessageIds().back();
            Message* lastMsg = MessageManger::instance().getMessageById(lastMsgId);

            if (lastMsg) {
                std::string messageText = lastMsg->getText();
                if (messageText.length() > 25) {
                    messageText = messageText.substr(0, 25) + "...";
                }

                if (messageText == "This Message was Deleted") {
                    previewLabel->setText("Message was deleted");
                    previewLabel->setStyleSheet("color:#999; font-style: italic;");
                }
                else {
                    previewLabel->setText(QString::fromStdString(messageText));
                    previewLabel->setStyleSheet("color:#666;");
                }
            }
            else {
                previewLabel->setText("Message not available");
                previewLabel->setStyleSheet("color:#666;");
            }
        }

        contentLayout->addLayout(headerLayout);
        contentLayout->addWidget(previewLabel);

        lay->addWidget(avatarLabel);
        lay->addLayout(contentLayout, 1);

        item->setSizeHint(panel->sizeHint());
        item->setData(Qt::UserRole,
            QString::fromStdString(room.getChatRoomID()));

        ui->chatRoomList->addItem(item);
        ui->chatRoomList->setItemWidget(item, panel);
    }

    ui->chatRoomList->setStyleSheet(
        "QListWidget {"
        "  border: none;"
        "  outline: none;"
        "}"
        "QListWidget::item {"
        "  border-bottom: 1px solid #e0e0e0;"
        "  padding: 0px;"
        "}"
        "QListWidget::item:selected {"
        "  background-color: #e6f7ff;"
        "  border-left: 3px solid #1890ff;"
        "}"
    );
}
void QtWidgetsApplication4::onChatRoomItemClicked(QListWidgetItem* item)
{
    std::string id = item->data(Qt::UserRole).toString().toStdString();
    Chatmanager::RoomPtr roomPtr = chatManager.getChatRoom(id);
    if (!roomPtr) return;

    std::string now = Chatroom::getCurrentTimestamp();
    roomPtr->updateLastSeen(currentuser, now);

    messagesWidget->setChatRoomId(id, *roomPtr);
    ui->stackedWidget->setCurrentWidget(messagesWidget);
}



void QtWidgetsApplication4::onNewChatButtonClicked()
{

    QMenu* menu = new QMenu(this);

    QAction* newContactAction = new QAction("New Contact", this);
    QAction* newGroupAction = new QAction("New Group", this);

    connect(newContactAction, &QAction::triggered,
        this, &QtWidgetsApplication4::newOneOnOneChatRequested);

    connect(newGroupAction, &QAction::triggered,
        this, &QtWidgetsApplication4::newGroupChatRequested);

    menu->addAction(newContactAction);
    menu->addAction(newGroupAction);

    QPoint pos = ui->newChatButton->mapToGlobal(
        QPoint(0, ui->newChatButton->height()));
    menu->exec(pos);
}

void QtWidgetsApplication4::onViewContactButtonClicked()
{
    Login login(FileManager::instance().getUsers());
	currentuser = login.getCurrentUserPhone();
    auto& users = FileManager::instance().getUsers();
    auto it = users.find(currentuser);
    if (it == users.end()) {
        QMessageBox::warning(this, "Error", "Current user not found");
        return;
    }

    projectwhatsAPP* contactsWindow = new projectwhatsAPP(&(it->second), this);

    contactsWindow->setWindowTitle("Contacts");
    contactsWindow->setAttribute(Qt::WA_DeleteOnClose);

    contactsWindow->setWindowModality(Qt::WindowModal);
    contactsWindow->show();

   
}

void QtWidgetsApplication4::openChatRoom(const std::string& chatRoomId)
{
    for (int i = 0; i < ui->chatRoomList->count(); ++i) {
        QListWidgetItem* item = ui->chatRoomList->item(i);
        if (item->data(Qt::UserRole).toString().toStdString() == chatRoomId) {
            ui->chatRoomList->setCurrentItem(item);
            onChatRoomItemClicked(item);
            return;
        }
    }

    Chatmanager::RoomPtr roomPtr = chatManager.getChatRoom(chatRoomId);
    if (roomPtr) {
        std::string now = Chatroom::getCurrentTimestamp();
        roomPtr->updateLastSeen(currentuser, now);

        messagesWidget->setChatRoomId(chatRoomId, *roomPtr);
        ui->stackedWidget->setCurrentWidget(messagesWidget);

        loadChatRooms();
    }
}

void QtWidgetsApplication4::onMessageAdded(const std::string& chatroomId)
{
    qDebug() << "Message added in room:" << QString::fromStdString(chatroomId);

    ui->chatRoomList->clear();

    loadChatRooms();

    for (int i = 0; i < ui->chatRoomList->count(); ++i) {
        QListWidgetItem* item = ui->chatRoomList->item(i);
        if (item->data(Qt::UserRole).toString().toStdString() == chatroomId) {
            ui->chatRoomList->setCurrentItem(item);
            break;
        }
    }
}


void QtWidgetsApplication4::onSearchTextChanged(const QString& searchText)
{
    lastSearchText = searchText;
    performSearch();
  
}

void QtWidgetsApplication4::performSearch()
{
    if (lastSearchText.isEmpty()) {
        loadChatRooms();
        return;
    }

    auto& users = FileManager::instance().getUsers();
    auto it = users.find(currentuser);
    if (it == users.end()) {
        qDebug() << "Current user not found for search";
        return;
    }

    std::vector<User::RoomPtr> searchResults =
        it->second.searchChats(lastSearchText.toStdString(), users);

    displaySearchResults(searchResults);
}



    void QtWidgetsApplication4::displaySearchResults(const std::vector<User::RoomPtr>&results)
    {
        ui->chatRoomList->clear();

        if (results.empty()) {
            QListWidgetItem* item = new QListWidgetItem("No matching chats found");
            item->setFlags(item->flags() & ~Qt::ItemIsSelectable);
            ui->chatRoomList->addItem(item);
            return;
        }

        const auto& usersMap = FileManager::instance().getUsers();
        auto userIt = usersMap.find(currentuser);
        if (userIt == usersMap.end()) return;
        const auto& contacts = userIt->second.getContacts();

        for (const auto& roomPtr : results)
        {
            const Chatroom& room = *roomPtr;
            QString displayName;

            if (room.getChatRoomType() == "one_to_one") {
                std::string otherId;
                for (const std::string& uid : room.getUserIds()) {
                    if (uid != currentuser) { otherId = uid; break; }
                }

                if (otherId.empty()) {
                    qWarning() << "[loadChatRooms] one_to_one room with no otherId. RoomID:"
                        << QString::fromStdString(room.getChatRoomID());
                    continue;
                }

                // Primary lookup: by contacts key (assumes key is phone/user id)
                auto cIt = contacts.find(otherId);

                // Secondary lookup: if not found by key, try matching by stored phoneNum
                if (cIt == contacts.end()) {
                    for (const auto& kv : contacts) {
                        if (kv.second.phoneNum == otherId) {
                            cIt = contacts.find(kv.first);
                            break;
                        }
                    }
                }

                if (cIt != contacts.end()) {
                    const auto& c = cIt->second;
                    std::string full = c.firstName;
                    if (!c.lastName.empty()) {
                        if (!full.empty()) full += " ";
                        full += c.lastName;
                    }
                    if (!full.empty()) {
                        displayName = QString::fromStdString(full);
                    }
                    else {
                        displayName = QString::fromStdString(c.phoneNum);
                    }
                }
                else {
                    // Not in contacts; try global user profile name as a nicer fallback
                    auto uIt = usersMap.find(otherId);
                    if (uIt != usersMap.end()) {
                        const auto& u = uIt->second;
                        std::string full;
                        if (!u.getFirstName().empty()) full += u.getFirstName();
                        if (!u.getLastName().empty()) {
                            if (!full.empty()) full += " ";
                            full += u.getLastName();
                        }
                        displayName = !full.empty()
                            ? QString::fromStdString(full)
                            : QString::fromStdString(otherId);
                    }
                    else {
                        displayName = QString::fromStdString(otherId);
                    }

                    // Debug: why didn’t we find it in contacts?
                    qDebug() << "[loadChatRooms] Contact not found in my contacts for otherId:"
                        << QString::fromStdString(otherId)
                        << " contacts count:" << static_cast<int>(contacts.size());
                }
            }
            else {
                displayName = QString::fromStdString(room.getChatRoomName());
            }

            QListWidgetItem* item = new QListWidgetItem();
            QWidget* panel = new QWidget();
            QVBoxLayout* lay = new QVBoxLayout(panel);
            lay->setContentsMargins(0, 0, 0, 0);

            QLabel* nameLabel = new QLabel(displayName);
            QFont nameFont = nameLabel->font();
            nameFont.setBold(true);
            if (room.getChatRoomType() == "group_chat")
                nameFont.setPointSize(nameFont.pointSize() + 2);
            nameLabel->setFont(nameFont);

            QLabel* previewLabel = new QLabel("No messages yet");

            if (!room.getMessageIds().empty()) {
                std::string lastMsgId = room.getMessageIds().back();
                Message* lastMsg = MessageManger::instance().getMessageById(lastMsgId);

                if (lastMsg) {
                    std::string messageText = lastMsg->getText();
                    if (messageText.length() > 25) {
                        messageText = messageText.substr(0, 25) + "...";
                    }

                    if (messageText == "This Message was Deleted") {
                        previewLabel->setText("Message was deleted");
                        previewLabel->setStyleSheet("color:#999; font-style: italic;");
                    }
                    else {
                        previewLabel->setText(QString::fromStdString(messageText));
                        previewLabel->setStyleSheet("color:#666;");
                    }
                }
                else {
                    previewLabel->setText("Message not available");
                    previewLabel->setStyleSheet("color:#666;");
                }
            }

            lay->addWidget(nameLabel);
            lay->addWidget(previewLabel);

            item->setSizeHint(panel->sizeHint());
            item->setData(Qt::UserRole,
                QString::fromStdString(room.getChatRoomID()));

            ui->chatRoomList->addItem(item);
            ui->chatRoomList->setItemWidget(item, panel);
        }
    }

    void QtWidgetsApplication4::onEditProf() {

		Login login(FileManager::instance().getUsers());
		currentuser = login.getCurrentUserPhone();
		auto& users = FileManager::instance().getUsers();
		auto it = users.find(currentuser);
		if (it == users.end()) {
			QMessageBox::warning(this, "Error", "Current user not found");
			return;
		}
		edit_profile* editProfileWindow = new edit_profile();
		editProfileWindow->setWindowTitle("Edit Profile");
		editProfileWindow->setAttribute(Qt::WA_DeleteOnClose);
		editProfileWindow->setWindowModality(Qt::WindowModal);
		editProfileWindow->show();

       
		



    }
    void QtWidgetsApplication4::openStoriesPage()
    {
        qDebug() << "Opening stories page...";

        // Get current user from your login system
        Login login(FileManager::instance().getUsers());
        std::string currentUser = login.getCurrentUserPhone();

        qDebug() << "Current user:" << QString::fromStdString(currentUser);

        if (currentUser.empty()) {
            QMessageBox::warning(this, "Error", "No user logged in!");
            return;
        }

        // Create stories page
        story* storiesPage = new story(currentUser, nullptr);  // Changed to nullptr

        qDebug() << "Story page created";

        // Connect the back signal
        connect(storiesPage, &story::backToChats, [this, storiesPage]() {
            storiesPage->close();
            storiesPage->deleteLater();
            this->show();
            });

        // Show stories page
        storiesPage->show();

        // Hide main window
        this->hide();
    }