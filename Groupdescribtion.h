#pragma once
#include <QDialog>
#include <string>
#include <memory>
#include <vector>
#include "ui_Groupdescribtion.h"

class Chatroom;

class Groupdescribtion : public QDialog
{
    Q_OBJECT

public:
    explicit Groupdescribtion(const std::string& chatroomId,
        const std::string& currentUserId,
        QWidget* parent = nullptr);
    ~Groupdescribtion();

    void refreshMembersList();
    void onAddMembersClicked();
    void onRemoveMembersClicked();
    void onMemberSelectionChanged();

private:
    void setupUI();
    std::vector<std::string> getSelectedMembers();

private:
    Ui::GroupDescriptionClass ui;   // ✅ matches ui_Groupdescribtion.h
    std::string m_chatroomId;
    std::string m_currentUserId;
    std::shared_ptr<Chatroom> m_chatroom;
};
