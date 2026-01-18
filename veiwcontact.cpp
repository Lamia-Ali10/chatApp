#include "veiwcontact.h"
#include "User.h"
#include "FileManager.h"
#include "Chatmanager.h"
#include <QMessageBox>
#include <QDebug>


veiwcontact::veiwcontact(const std::string& currentUser,
    const std::string& groupId,
    QWidget* parent)
    : QDialog(parent),
    m_currentUser(currentUser),
    m_groupId(groupId)
{
    ui.setupUi(this);
    setWindowTitle("Add members");

    // Create model
    m_model = new QStandardItemModel(this);
    ui.contactsList->setModel(m_model);

    // Load existing group members if editing
    if (!m_groupId.empty()) {
        Chatmanager chatMgr;
        auto room = chatMgr.getChatRoom(m_groupId);
        if (room) {
            for (const auto& userId : room->getUserIds()) {
                m_existingMembers.insert(userId);
            }
        }
    }

    // Connect signals
    connect(ui.searchBar, &QLineEdit::textChanged,
        this, &veiwcontact::onSearchTextChanged);
    connect(ui.addButton, &QPushButton::clicked,
        this, &veiwcontact::onAddButtonClicked);
    connect(ui.cancelButton, &QPushButton::clicked,
        this, &veiwcontact::onCancelButtonClicked);
    connect(m_model, &QStandardItemModel::itemChanged,
        this, &veiwcontact::onItemChanged);

    ui.searchBar->setPlaceholderText("Search contacts...");
    ui.addButton->setEnabled(false);

    loadContactsForSelection();
}

veiwcontact::~veiwcontact()
{
}

void veiwcontact::loadContactsForSelection()
{
    m_model->clear();

    auto& users = FileManager::instance().getUsers();
    auto userIt = users.find(m_currentUser);
    if (userIt == users.end()) return;

    // Get contacts using the public method
    const auto& contacts = userIt->second.getContacts();

    for (const auto& pair : contacts) {
        const std::string& phone = pair.first;
        const auto& contactInfo = pair.second;  // Using auto to avoid accessing private type
        
        // Skip if already in group
        if (m_existingMembers.find(phone) != m_existingMembers.end()) {
            continue;
        }

        // Skip if not a registered user
        if (users.find(phone) == users.end()) {
            continue;
        }

        QString displayName = QString::fromStdString(
            contactInfo.firstName + " " + contactInfo.lastName
        );

        auto* item = new QStandardItem(displayName);
        item->setCheckable(true);
        item->setCheckState(Qt::Unchecked);
        item->setData(QString::fromStdString(phone), Qt::UserRole);

        m_model->appendRow(item);
    }

    if (m_model->rowCount() == 0) {
        auto* item = new QStandardItem("No contacts available to add");
        item->setEnabled(false);
        m_model->appendRow(item);
        ui.addButton->setEnabled(false);
    }
}

void veiwcontact::onItemChanged(QStandardItem* item)
{
    if (!item->isCheckable()) return;

    std::string phone = item->data(Qt::UserRole).toString().toStdString();

    if (item->checkState() == Qt::Checked) {
        m_selectedContacts.insert(phone);
    }
    else {
        m_selectedContacts.erase(phone);
    }

    ui.addButton->setEnabled(!m_selectedContacts.empty());

    if (!m_selectedContacts.empty()) {
        ui.addButton->setText(QString("Add (%1)").arg(m_selectedContacts.size()));
    }
    else {
        ui.addButton->setText("Add");
    }
}

void veiwcontact::onSearchTextChanged(const QString& searchText)
{
    for (int i = 0; i < m_model->rowCount(); ++i) {
        QStandardItem* item = m_model->item(i);

        if (item && item->isEnabled()) {
            QString name = item->text();
            bool matches = name.contains(searchText, Qt::CaseInsensitive);
            ui.contactsList->setRowHidden(i, !matches);
        }
    }
}

void veiwcontact::onAddButtonClicked()
{
    if (m_selectedContacts.empty()) {
        QMessageBox::warning(this, "Warning", "Please select at least one contact");
        return;
    }

    accept();
}

void veiwcontact::onCancelButtonClicked()
{
    reject();
}

std::vector<std::string> veiwcontact::getSelectedContacts() const
{
    return std::vector<std::string>(m_selectedContacts.begin(),
        m_selectedContacts.end());
}