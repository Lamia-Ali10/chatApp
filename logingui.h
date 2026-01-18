#pragma once

#include <QMainWindow>
#include "ui_logingui.h"
#include <QMessageBox>
#include "login.h"
#include "User.h"
#include "FileManager.h"
#include "Registrationgui.h"
#include "QtWidgetsApplication4.h"  
#include <unordered_map>
#include <string>

class logingui : public QMainWindow
{
    Q_OBJECT

public:
    logingui(QWidget* parent = nullptr);
    ~logingui();
    void login(const QString& phone_num, const QString& password);

private:
    Ui::logincontClass ui;
    Login loginOBJ;

private slots:
    void onLogin_click();
    void onRegister_click();
};