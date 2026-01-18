#pragma once

#include <QDialog>
#include "ui_profiledescription.h"
#include "Chatroom.h"
#include "Chatmanager.h"
#include <memory>
#include <string>
#include "QtWidgetsApplication4.h" 

class QtWidgetsApplication4; 

class profiledescription : public QDialog
{
    Q_OBJECT

public:
    profiledescription(QWidget* parent = nullptr);
    ~profiledescription();

    void load_contacts(
        const std::string& firstName,
        const std::string& lastName,
        const std::string& phoneNum,
        const std::string& aboutDescription
        );

    void setCurrentUser(const std::string& phoneNum) { m_currentUserPhone = phoneNum; }

    void setMainWindow(QtWidgetsApplication4* mainWindow) { m_mainWindow = mainWindow; }

private slots:
    void on_openChat_clicked();

private:
    Ui::profiledescription ui;
    std::string m_contactPhone;        
    std::string m_currentUserPhone;    
    QtWidgetsApplication4* m_mainWindow; 
    Chatmanager m_chatManager;         
private:
    void setCircularPhoto(const QPixmap& pixmap);

};