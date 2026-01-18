#include "projectwhatsAPP.h"
#include "User.h"
#include <QMessageBox>
#include <QListWidgetItem>
#include <QDebug>
#include <QListWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QHBoxLayout>
#include <QIcon>
#include <QPixmap>
#include <QFileDialog>
#include <QFile>
#include <QDir>
#include <QTextStream>
#include "ui_projectwhatsAPP.h"
#include "ui_profiledescription.h"
#include "profiledescription.h"
projectwhatsAPP::projectwhatsAPP(User* loggedIn, QWidget* parent)
    : QMainWindow(parent), m_user(loggedIn)
{
    ui.setupUi(this);


    // ? create the model, attach it once
    m_model = new QStandardItemModel(this);
    ui.listContacts->setModel(m_model);

    loadContacts();

    connect(ui.listContacts, &QListView::clicked,
        this, &projectwhatsAPP::on_listContacts_clicked);
}

void projectwhatsAPP::loadContacts()
{
    m_model->clear(); 


    for (const auto& pair : m_user->getContacts()) {
        const auto& c = pair.second;
        QString  text = QString::fromStdString(c.firstName + " " + c.lastName);

        // ? build a QStandardItem rather than QListWidgetItem
        auto* item = new QStandardItem(text);
        item->setData(QString::fromStdString(c.userId), Qt::UserRole);
        item->setToolTip(QString::fromStdString(c.phoneNum));

        m_model->appendRow(item);
    }
}

void projectwhatsAPP::on_listContacts_clicked(const QModelIndex& index)
{
    if (!index.isValid()) return;

    const QString contactIdQ = index.data(Qt::UserRole).toString();
    const std::string contactId = contactIdQ.toStdString();

    // Global users map
    auto& usersMap = FileManager::instance().getUsers();

    // Find current user in FileManager
    const std::string myId = m_user->getPhoneNum();
    auto meIt = usersMap.find(myId);
    if (meIt == usersMap.end()) return;

    // Current user's contacts from FileManager
    const auto& myContacts = meIt->second.getContacts();

    // Lookup the clicked contact in current user's contacts
    auto cIt = myContacts.find(contactId);
    // If not found in local contacts, optionally fallback to global user profile
    const bool hasLocalContact = (cIt != myContacts.end());

    // Create the profile dialog
    auto* profileDialog = new profiledescription(this);
    profileDialog->setAttribute(Qt::WA_DeleteOnClose);
    profileDialog->setCurrentUser(myId);

    if (auto* mainApp = qobject_cast<QtWidgetsApplication4*>(this->parent())) {
        profileDialog->setMainWindow(mainApp);
    }

    // Enrich with global user profile if available (about/photo)
    auto uIt = usersMap.find(contactId);

    if (hasLocalContact) {
        const auto& contact = cIt->second; // local alias/name, phone

        if (uIt != usersMap.end()) {
            const User& contactUser = uIt->second;
            profileDialog->load_contacts(
                contact.firstName,
                contact.lastName,
                contact.phoneNum,
                contactUser.getAboutDescription()
            );
        }
        else {
            profileDialog->load_contacts(
                contact.firstName,
                contact.lastName,
                contact.phoneNum,
                "No profile description available"
              
            );
        }
    }
    else {
        // Not in local contacts; show whatever we can from global user
        if (uIt == usersMap.end()) {
            // Nothing to show
            profileDialog->deleteLater();
            return;
        }

        const User& u = uIt->second;
        std::string fullFirst = u.getFirstName();
        std::string fullLast = u.getLastName();

        profileDialog->load_contacts(
            fullFirst,
            fullLast,
            contactId,
            u.getAboutDescription()
        );
    }

    profileDialog->show();
   
}