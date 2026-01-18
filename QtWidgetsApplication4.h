#pragma once
#include <QMainWindow>
#include <QListWidgetItem>
#include <string>
#include <QPushButton>
#include "Chatmanager.h"
#include "Chatroom.h"
#include "FileManager.h"
#include "ui_QtWidgetsApplication4.h"
#include "MessageManger.h"
#include "new_contact.h"
#include "projectwhatsAPP.h"
#include "add_newGroup.h"
#include "story.h"

class trial2;                     

namespace Ui { class QtWidgetsApplication4Class; }

class QtWidgetsApplication4 : public QMainWindow
{
    Q_OBJECT
public:
    explicit QtWidgetsApplication4(QWidget* parent = nullptr);
    ~QtWidgetsApplication4() override;

    void setCurrentUser(const QString& phone);
    void openChatRoom(const std::string& chatRoomId);

signals:
    void newOneOnOneChatRequested();
    void newGroupChatRequested();
public slots:
    void loadChatRooms();                  

private slots:
    void onChatRoomItemClicked(QListWidgetItem* item);
    void onNewChatButtonClicked();
	void onViewContactButtonClicked();
    void onEditProf();
    void onMessageAdded(const std::string& chatroomId); 
    void onSearchTextChanged(const QString& searchText);
    void performSearch();
    void openStoriesPage();
private:
    Ui::QtWidgetsApplication4Class* ui{ nullptr };
    Chatmanager  chatManager;
    std::string  currentuser;              
    trial2* messagesWidget{ nullptr };
    QString lastSearchText; 

    // Add this method declaration 
    void displaySearchResults(const std::vector<User::RoomPtr>& results);
};