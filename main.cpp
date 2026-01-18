#include "QtWidgetsApplication4.h"
#include <QApplication>
#include "Chatdata.h"
#include <QMessageBox>
#include "MessageManger.h"
#include "FileManager.h"
#include "User.h"
#include <QDebug>
#include <unordered_map>
#include <string>
#include <memory>
#include <vector>
#include <algorithm>
#include <iostream>
#include <stack>
#include <fstream>
#include "Chatmanager.h"
#include "Registrationgui.h"
#include "Registration.h"
#include "Chatroom.h"
#include "logingui.h"
#include "trial2.h"


int main(int argc, char* argv[])
{
    QApplication a(argc, argv);

    // 1. Load everything first
    FileManager& fm = FileManager::instance();
    auto& users = fm.getUsers();
    fm.loadUsers(users);

    Chatdata::loadFromFile("chatrooms.txt");
    Chatdata chatdata;
    fm.loadContacts(users, chatdata);

    // 2. Purge expired stories
    fm.purgeExpiredStoriesAll(24);

    // 3. Initialize other managers
    MessageManger::instance().fixAllMessageStatuses();

    // 4. Create login and get current user
    Login loginOBJ(fm.getUsers());
    logingui w;
    w.show();

    
    QObject::connect(&a, &QApplication::aboutToQuit, [&]() {
        fm.saveUsers(fm.getUsers());
        fm.saveContacts(fm.getUsers());

        // Get current user if logged in
        string currentuser = loginOBJ.getCurrentUserPhone();
        if (!currentuser.empty()) {
            fm.saveUserState(fm.getUsers()[currentuser]);
        }

        Chatdata::saveToFile("chatrooms.txt");
        });

    return a.exec();
}