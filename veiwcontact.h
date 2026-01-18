#pragma once
#include <QDialog>
#include <QStandardItemModel>
#include <vector>
#include <string>
#include <set>
#include "ui_veiwcontact.h"



class veiwcontact : public QDialog
{
    Q_OBJECT

public:
    veiwcontact(const std::string& currentUser,
        const std::string& groupId = "",
        QWidget* parent = nullptr);
    ~veiwcontact();

    std::vector<std::string> getSelectedContacts() const;
  

    
   
private slots:
    void onSearchTextChanged(const QString& text);
    void onAddButtonClicked();
    void onCancelButtonClicked();
    void onItemChanged(QStandardItem* item);

private:
    Ui::veiwcontact ui;
    std::string m_currentUser;
    std::string m_groupId;
    std::set<std::string> m_selectedContacts;
    std::set<std::string> m_existingMembers;
    QStandardItemModel* m_model;

    void loadContactsForSelection();
};