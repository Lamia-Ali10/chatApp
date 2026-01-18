#pragma once
#include <QtWidgets/QMainWindow>
#include <QListWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QAction>
#include "ui_trial2.h"
#include "Chatroom.h"
#include "Chatmanager.h"
#include "QtWidgetsApplication4.h"

class trial2 : public QMainWindow
{
    Q_OBJECT
public:
    explicit trial2(QWidget* parent = nullptr);
    ~trial2();

    void setChatRoomId(const std::string& id, Chatroom& roomRef);
    void setCurrentUser(const std::string& id);

protected:
    // Add this for event filter!
    bool eventFilter(QObject* obj, QEvent* event);

private slots:
    void onSendClicked();
    void displayMessages();
    void showContextMenu(const QPoint& pos);
    void deleteSelectedMessage();
    void undoSelectedMessage();

private:
    // Add this if used
    void onHeaderClicked();

signals:
    void messageAdded(const std::string& chatroomId);
    void headerClicked(const std::string& chatroomId, bool isGroup); // Add this
private:
    Ui::trial2Class ui;
    QListWidget* messageListWidget{};
    QLineEdit* messageInput{};
    QPushButton* sendButton{};

    QAction* deleteAction{};
    QAction* undoAction{};

    std::string   selectedMessageId;
    std::string   chatroomID;
    Chatroom* currentRoom = nullptr;
    std::string   CurrentUser;

    Chatmanager   chat;
};
