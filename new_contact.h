#pragma once

#include <QWidget>
#include "ui_new_contact.h"
#include "FileManager.h"
#include <QMessageBox>
#include <string>
#include "Login.h"
using namespace std;

class new_contact : public QWidget
{
    Q_OBJECT

public:
    new_contact(QWidget* parent = nullptr);
    ~new_contact();

    void setCurrentUser(const string& userPhone) { m_currentUserPhone = userPhone; }

private:
    Ui::new_contactClass ui;
    string m_currentUserPhone;

    void add_newcontact(const string& phone, const string& firstName, const string& lastName);

private slots:
    void on_save_contact_button_clicked();
};