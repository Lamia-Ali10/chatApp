#pragma once

#include <QWidget>
#include "ui_add_newGroup.h"
#include "User.h"
#include "FileManager.h"
#include "Chatroom.h"
#include "Chatmanager.h"
#include "Login.h"
#include <QMessageBox>
#include <algorithm>

class add_newGroup : public QWidget
{
    Q_OBJECT

public:
    add_newGroup(QWidget* parent = nullptr);
    ~add_newGroup();

    void setCurrentUser(const std::string& userPhone) {
        m_currentUserPhone = userPhone;
    }

    void create_group(const std::string& name,
        const std::vector<std::string>& userIds,
        const std::string& creatorId);

private:
    Ui::add_newGroupClass ui;
    vector<string> selectedUserIds;
    std::string m_currentUserPhone; 

private slots:
    void on_create_group_button_clicked();
    void select_members();  
};