#pragma once
#include <QtWidgets/QMainWindow>
#include <QStandardItemModel>        
#include "ui_projectwhatsAPP.h"
#include "User.h"
#include "FileManager.h"
class projectwhatsAPP : public QMainWindow
{
    Q_OBJECT
public:
    explicit projectwhatsAPP(User* loggedIn, QWidget* parent = nullptr);

private slots:
    void on_listContacts_clicked(const QModelIndex& index);

private:
    void loadContacts();

    Ui::projectwhatsAPPClass ui;
    User* m_user = nullptr;  
    QStandardItemModel* m_model = nullptr;   
};