#include "trial2.h"
#include "MessageManger.h"
#include "FileManager.h"
#include "Login.h"
#include <QMenu>
#include "Groupdescribtion.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QFrame>
#include <QDateTime>
#include <QPainter>
#include <QPainterPath>
#include <QEvent>
#include <QMouseEvent>

#include <QTimer>



trial2::trial2(QWidget* parent) : QMainWindow(parent)
{
    ui.setupUi(this);

    messageListWidget = ui.messageListWidget;
    messageInput = ui.messageInput;
    sendButton = ui.sendButton;

    // Style the message list widget
    messageListWidget->setStyleSheet(
        "QListWidget { "
        "  background-color: #F0F0F5; "
        "  background-image: url(''); "
        "  border: none; "
        "  outline: none; "
        "}"
        "QListWidget::item { "
        "  background-color: transparent; "
        "  border: none; "
        "  padding: 2px; "
        "}"
        "QListWidget::item:selected { "
        "  background-color: transparent; "
        "}"
    );

    // Remove selection rectangle
    messageListWidget->setFocusPolicy(Qt::NoFocus);
    messageListWidget->setSelectionMode(QAbstractItemView::SingleSelection);

    /* Make header clickable */
    ui.chatroomNameLabel->setCursor(Qt::PointingHandCursor);
    ui.chatroomNameLabel->installEventFilter(this);

    // Style the input area
    messageInput->setStyleSheet(
        "QLineEdit { "
        "  border: 1px solid #1e3a5f; "
        "  border-radius: 20px; "
        "  padding: 12px 20px; "
        "  font-size: 14px; "
        "  max-width: 700px; "  // FORCE MAXIMUM WIDTH
        "}"
    );

    // Style send button
    sendButton->setStyleSheet(
        "QPushButton { "
        "  background-color: #1e3a5f; "
        "  color: white; "
        "  border: none; "
        "  border-radius: 18px; "
        "  padding: 8px 16px; "
        "  font-weight: bold; "
        "  min-width: 80px; "    // FORCE MINIMUM WIDTH
        "  max-width: 100px; "   // FORCE MAXIMUM WIDTH
        "}"
        "QPushButton:hover { "
        "  background-color: #15293f; "
        "}"
    );

    // FORCE FIXED SIZES - NUCLEAR OPTION
    messageInput->setMaximumWidth(700);
    messageInput->setMinimumWidth(400);
    sendButton->setMaximumWidth(100);
    sendButton->setMinimumWidth(80);
    sendButton->setFixedWidth(90);

    /* current user fallback */
    if (CurrentUser.empty()) {
        Login l(FileManager::instance().getUsers());
        CurrentUser = l.getCurrentUserPhone();
    }

    /* context-menu */
    messageListWidget->setContextMenuPolicy(Qt::CustomContextMenu);
    deleteAction = new QAction("Delete", this);
    undoAction = new QAction("Undo", this);

    connect(sendButton, &QPushButton::clicked,
        this, &trial2::onSendClicked);

    connect(messageListWidget, &QListWidget::customContextMenuRequested,
        this, &trial2::showContextMenu);

    connect(deleteAction, &QAction::triggered,
        this, &trial2::deleteSelectedMessage);
    connect(undoAction, &QAction::triggered,
        this, &trial2::undoSelectedMessage);

    // ABSOLUTE FINAL SOLUTION - FORCE POSITIONING MULTIPLE TIMES WITH MATCHING HEIGHT
    QTimer::singleShot(50, this, [this]() {
        sendButton->setFixedSize(150, 75);  // Increased height from 40 to 55
        messageInput->setMaximumWidth(650);
        });

    QTimer::singleShot(200, this, [this]() {
        sendButton->setFixedSize(150, 75);  // Increased height from 40 to 55
        messageInput->setMaximumWidth(650);
        });

    QTimer::singleShot(500, this, [this]() {
        sendButton->setFixedSize(150, 75);  // Increased height from 40 to 55
        messageInput->setMaximumWidth(650);
        });
}

trial2::~trial2() = default;

bool trial2::eventFilter(QObject* obj, QEvent* event) {
    if (obj == ui.chatroomNameLabel && event->type() == QEvent::MouseButtonPress) {
        onHeaderClicked();
        return true;
    }
    // Important: call QObject::eventFilter, not QMainWindow,
    // since QObject declares the function as virtual
    return QObject::eventFilter(obj, event);
}

void trial2::onHeaderClicked() {
    if (currentRoom) {
        bool isGroup = (currentRoom->getChatRoomType() != "one_to_one");

        if (isGroup) {
            Groupdescribtion* groupDialog = new Groupdescribtion(
                chatroomID,
                CurrentUser,
                this
            );
            groupDialog->setAttribute(Qt::WA_DeleteOnClose);
            groupDialog->show();
        }

        emit headerClicked(chatroomID, isGroup);
    }
}

void trial2::displayMessages()
{
    MessageManger::instance().fixAllMessageStatuses();

    if (currentRoom) {
        MessageManger::instance().markMessagesSeen(*currentRoom, CurrentUser);
    }

    messageListWidget->clear();

    const auto& messages = MessageManger::instance().getMessages();
    const auto& usersMap = FileManager::instance().getUsers();

    // Group messages by date
    QMap<QString, QList<const Message*>> messagesByDate;

    for (const auto& kv : messages) {
        const Message& msg = kv.second;
        if (msg.getChatroomID() != chatroomID) continue;

        QString dateStr = QString::fromStdString(msg.getStatus().getDateSent());
        messagesByDate[dateStr].append(&msg);
    }

    // Display messages with date separators
    for (auto it = messagesByDate.begin(); it != messagesByDate.end(); ++it) {
        // Add date separator
        QListWidgetItem* dateItem = new QListWidgetItem();
        QWidget* dateWidget = new QWidget();
        QHBoxLayout* dateLayout = new QHBoxLayout(dateWidget);
        dateLayout->setContentsMargins(0, 10, 0, 10);

        QLabel* dateLabel = new QLabel(it.key());
        dateLabel->setStyleSheet(
            "background-color: rgba(255, 255, 255, 0.9);"
            "color: #666;"
            "padding: 5px 12px;"
            "border-radius: 15px;"
            "font-size: 12px;"
        );
        dateLabel->setAlignment(Qt::AlignCenter);

        dateLayout->addStretch();
        dateLayout->addWidget(dateLabel);
        dateLayout->addStretch();

        dateItem->setSizeHint(dateWidget->sizeHint());
        messageListWidget->addItem(dateItem);
        messageListWidget->setItemWidget(dateItem, dateWidget);

        // Add messages for this date
        for (const Message* msg : it.value()) {
            bool isMyMessage = (msg->getSenderID() == CurrentUser);

            QListWidgetItem* item = new QListWidgetItem();
            item->setData(Qt::UserRole, QString::fromStdString(msg->getMessageID()));

            // Create message widget
            QWidget* messageContainer = new QWidget();
            QHBoxLayout* containerLayout = new QHBoxLayout(messageContainer);
            containerLayout->setContentsMargins(10, 2, 10, 2);

            // Create bubble widget - IDENTICAL STYLING FOR BOTH
            QWidget* bubble = new QWidget();
            bubble->setMaximumWidth(400);

            QVBoxLayout* bubbleLayout = new QVBoxLayout(bubble);
            bubbleLayout->setContentsMargins(12, 8, 12, 8);
            bubbleLayout->setSpacing(2);

            // IDENTICAL bubble styling - only color difference
            QString bubbleStyle;
            if (isMyMessage) {
                // Navy background for sent messages
                bubbleStyle = "background-color: #1e3a5f; border-radius: 10px;";
            }
            else {
                // White background for received messages - SAME STYLE AS NAVY
                bubbleStyle = "background-color: white; border-radius: 10px;";
            }
            bubble->setStyleSheet(bubbleStyle);

            // Add sender name for group chats (only for others' messages)
            if (!isMyMessage && currentRoom && currentRoom->getChatRoomType() != "one_to_one") {
                std::string senderName = msg->getSenderID();
                auto userIt = usersMap.find(msg->getSenderID());
                if (userIt != usersMap.end()) {
                    senderName = userIt->second.getFirstName();
                }

                QLabel* senderLabel = new QLabel(QString::fromStdString(senderName));
                senderLabel->setStyleSheet("color: #4A90E2; font-weight: bold; font-size: 13px;");
                bubbleLayout->addWidget(senderLabel);
            }

            // Add message text
            QLabel* textLabel = new QLabel(QString::fromStdString(msg->getText()));
            textLabel->setWordWrap(true);

            // Text color based on bubble background
            if (isMyMessage) {
                textLabel->setStyleSheet("color: white; font-size: 14px;");  // White text on navy
            }
            else {
                textLabel->setStyleSheet("color: #262626; font-size: 14px;");  // Dark text on white
            }

            // Special style for deleted messages
            if (msg->getText() == "This Message was Deleted") {
                if (isMyMessage) {
                    textLabel->setStyleSheet("color: #cccccc; font-style: italic; font-size: 14px;");
                }
                else {
                    textLabel->setStyleSheet("color: #999; font-style: italic; font-size: 14px;");
                }
            }

            bubbleLayout->addWidget(textLabel);

            // Add time and status in a horizontal layout
            QHBoxLayout* bottomLayout = new QHBoxLayout();
            bottomLayout->setContentsMargins(0, 0, 0, 0);

            QString timeStr = QString::fromStdString(msg->getStatus().getTimeSent());
            QLabel* timeLabel = new QLabel(timeStr);

            if (isMyMessage) {
                timeLabel->setStyleSheet("color: #cccccc; font-size: 11px;");
            }
            else {
                timeLabel->setStyleSheet("color: #999; font-size: 11px;");
            }

            bottomLayout->addWidget(timeLabel);
            bottomLayout->addStretch();

            // Add status icon for sent messages
            if (isMyMessage) {
                const std::string& status = msg->getStatus().getStatusType();
                QString statusIcon;
                QString statusColor;

                if (status == "seen") {
                    statusIcon = "✓✓";
                    statusColor = "#4FC3F7";
                }
                else if (status == "delivered") {
                    statusIcon = "✓✓";
                    statusColor = "#cccccc";
                }
                else {
                    statusIcon = "✓";
                    statusColor = "#cccccc";
                }

                QLabel* statusLabel = new QLabel(statusIcon);
                statusLabel->setStyleSheet(QString("color: %1; font-size: 14px; font-weight: bold;").arg(statusColor));
                bottomLayout->addWidget(statusLabel);
            }

            bubbleLayout->addLayout(bottomLayout);

            // Alignment with same margins
            if (isMyMessage) {
                containerLayout->addStretch();
                containerLayout->addWidget(bubble);
                containerLayout->setContentsMargins(50, 2, 10, 2);
            }
            else {
                containerLayout->addWidget(bubble);
                containerLayout->addStretch();
                containerLayout->setContentsMargins(10, 2, 50, 2);
            }

            // Set item size and add to list
            item->setSizeHint(QSize(0, bubble->sizeHint().height() + 10));
            messageListWidget->addItem(item);
            messageListWidget->setItemWidget(item, messageContainer);
        }
    }

    messageListWidget->scrollToBottom();
}

// COMPLETE onSendClicked function
void trial2::onSendClicked()
{
    Login l(FileManager::instance().getUsers());
    CurrentUser = l.getCurrentUserPhone();

    QString qtext = messageInput->text();
    if (qtext.isEmpty()) return;

    // Step 1: Send the message
    MessageManger::instance().sendMessage(CurrentUser,
        chatroomID,
        qtext.toStdString());

    std::string msgId = MessageManger::instance().getLastCreatedMessageId();

    // Step 2: Update room and user data properly
    if (currentRoom) {
        // Add message to room
        currentRoom->addMessageId(msgId, true);

        // Update last activity timestamp
        std::string now = Chatroom::getCurrentTimestamp();
        currentRoom->setLastActivityFromTimestamp(now);

        // IMPORTANT: Remove the room with THIS ID from global map before updating
        auto& roomMap = Chatdata::getRooms();
        std::shared_ptr<Chatroom> roomPtr = roomMap[chatroomID];

        // Now update user's roomsByTime properly
        auto& users = FileManager::instance().getUsers();
        auto userIt = users.find(CurrentUser);
        if (userIt != users.end()) {
            // Remove the room based on ID, not pointer
            for (auto it = userIt->second.roomsByTime.begin(); it != userIt->second.roomsByTime.end();) {
                if ((*it)->getChatRoomID() == chatroomID) {
                    it = userIt->second.roomsByTime.erase(it);
                }
                else {
                    ++it;
                }
            }

            // Now add the updated room pointer
            userIt->second.roomsByTime.insert(roomPtr);

            // Save the updated user state
        }

        // Save the chatroom data
    }

    messageInput->clear();
    displayMessages();

    // Emit signal to notify that a message was added to this chatroom
    emit messageAdded(chatroomID);
}

void trial2::showContextMenu(const QPoint& pos)
{
    QListWidgetItem* item = messageListWidget->itemAt(pos);
    if (!item) return;

    selectedMessageId = item->data(Qt::UserRole).toString().toStdString();

    Message* m = MessageManger::instance().getMessageById(selectedMessageId);
    bool deleted = m && m->getText() == "This Message was Deleted";
    deleteAction->setEnabled(!deleted);

    QMenu menu(this);
    menu.addAction(deleteAction);
    menu.addAction(undoAction);
    menu.exec(messageListWidget->viewport()->mapToGlobal(pos));
}

void trial2::deleteSelectedMessage()
{
    if (MessageManger::instance().DeleteMessage(selectedMessageId))
        displayMessages();
}

void trial2::undoSelectedMessage()
{
    if (MessageManger::instance().UndoMessage(selectedMessageId))
        displayMessages();
}

void trial2::setChatRoomId(const std::string& id, Chatroom& roomRef)
{
    chatroomID = id;
    currentRoom = &roomRef;

    const auto& usersMap = FileManager::instance().getUsers();
    QString displayName;
    auto lastSeenInfo = roomRef.getOtherUsersLastSeen(CurrentUser);

    if (roomRef.getChatRoomType() == "one_to_one") {
        std::string otherId;
        for (const std::string& uid : roomRef.getUserIds())
            if (uid != CurrentUser) { otherId = uid; break; }

        if (!otherId.empty()) {
            auto meIt = usersMap.find(CurrentUser);
            if (meIt != usersMap.end()) {
                const auto& contacts = meIt->second.getContacts();
                auto cIt = contacts.find(otherId);
                if (cIt != contacts.end())
                    displayName = QString::fromStdString(
                        cIt->second.firstName + " " + cIt->second.lastName);
            }
            if (displayName.isEmpty())
                displayName = QString::fromStdString(otherId);
        }

        QString lastSeenText = "not seen yet";
        for (const auto& p : lastSeenInfo)
            if (p.first == otherId) { lastSeenText = QString::fromStdString(p.second); break; }

        ui.lastSeenLabel->setText(
            QString("<html><head/><body><p><span style=\"font-size:9pt; color:#707070;\">%1</span></p></body></html>")
            .arg(lastSeenText.startsWith("not") ? lastSeenText
                : "last seen " + lastSeenText));
    }
    else   /* --------- group chat ---------- */
    {
        displayName = QString::fromStdString(roomRef.getChatRoomName());

        /* For group chats, just hide or clear the last seen label */
        ui.lastSeenLabel->setText("");
    }

    /* chatroom title (navy) - now clickable */
    ui.chatroomNameLabel->setText(
        QString("<html><head/><body><p><span style=\"font-size:14pt; color:#1e3a5f;\">%1</span></p></body></html>")
        .arg(displayName));

    /* finally refresh list - this will also mark messages as seen */
    displayMessages();
}

void trial2::setCurrentUser(const std::string& id)
{
    CurrentUser = id;
}