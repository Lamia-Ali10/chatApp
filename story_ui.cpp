#include "story_ui.h"
#include "ui_story_ui.h"
#include <QMessageBox>
#include <QListWidgetItem>


story_ui::story_ui(const std::string& currentUserPhone, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::story_ui)
    , currentUserPhone_(currentUserPhone)
{
    ui->setupUi(this);
    
    // Connect signals to slots
    connect(ui->createStoryBtn, &QPushButton::clicked, this, &story_ui::onCreateStoryClicked);
    connect(ui->myStoriesBtn, &QPushButton::clicked, this, &story_ui::onMyStoriesClicked);
    connect(ui->contactsStoriesList, &QListWidget::itemDoubleClicked, this, &story_ui::onContactStoryClicked);
    connect(ui->backBtn, &QPushButton::clicked, this, &story_ui::onBackClicked);
    
    // Load initial data
    refreshStories();
}

story_ui::~story_ui()
{
    delete ui;
}

void story_ui::refreshStories()
{
    // Purge expired stories
    FileManager::instance().purgeExpiredStoriesAll(24);
    
    // Reload the lists
    loadContactsStories();
    updateMyStoriesButton();
}

void story_ui::loadContactsStories()
{
    ui->contactsStoriesList->clear();
    
    // Get contacts' stories
    contactsStories_ = FileManager::instance().getContactsStories(currentUserPhone_, 24);
    
    // Add each contact with stories to the list
    for (const auto& contactStory : contactsStories_) {
        const std::string& phoneNum = contactStory.first;
        const auto& stories = contactStory.second;
        
        // Get user name
        auto& users = FileManager::instance().getUsers();
        auto userIt = users.find(phoneNum);
        
        QString displayName = QString::fromStdString(phoneNum);
        if (userIt != users.end()) {
            displayName = QString::fromStdString(userIt->second.getFullName());
        }
        
        // Create list item
        QString itemText = QString("%1 (%2 stories)").arg(displayName).arg(stories.size());
        auto* item = new QListWidgetItem(itemText, ui->contactsStoriesList);
        item->setData(Qt::UserRole, QString::fromStdString(phoneNum));
    }
    
    // Show message if no stories
    if (contactsStories_.empty()) {
        ui->contactsStoriesList->addItem("No contacts with active stories");
    }
}

void story_ui::updateMyStoriesButton()
{
    // Get my stories
    auto myStories = FileManager::instance().getStoriesForUser(currentUserPhone_);
    
    // Update button text
    if (!myStories.empty()) {
        ui->myStoriesBtn->setText(QString("My Stories (%1)").arg(myStories.size()));
    } else {
        ui->myStoriesBtn->setText("My Stories (0)");
    }
}

void story_ui::onCreateStoryClicked()
{
    // For now, just show a message
    QMessageBox::information(this, "Create Story", "Create Story Dialog will open here");
    // TODO: Open CreateStoryDialog
}

void story_ui::onMyStoriesClicked()
{
    auto myStories = FileManager::instance().getStoriesForUser(currentUserPhone_);
    
    if (myStories.empty()) {
        QMessageBox::information(this, "No Stories", "You haven't posted any stories yet.");
        return;
    }
    
    // For now, show count
    QMessageBox::information(this, "My Stories", 
        QString("You have %1 active stories").arg(myStories.size()));
    // TODO: Open StoryViewerDialog
}

void story_ui::onContactStoryClicked()
{
    auto* item = ui->contactsStoriesList->currentItem();
    if (!item) return;
    
    QString phoneNum = item->data(Qt::UserRole).toString();
    QMessageBox::information(this, "View Story", 
        QString("Viewing stories for: %1").arg(phoneNum));
    // TODO: Open StoryViewerDialog for this contact
}

void story_ui::onBackClicked()
{
    emit backToChats();
}