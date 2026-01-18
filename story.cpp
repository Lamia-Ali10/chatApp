#include "story.h"
#include "ui_story.h"
#include "FileManager.h"
#include <QMessageBox>
#include <QListWidgetItem>
#include <QPixmap>
#include <QDateTime>
#include <QFileDialog>
#include <QInputDialog>
#include <QPushButton>
#include <QListWidget>
#include <QLabel>

story::story(const std::string& currentUserPhone, QWidget* parent)
    : QWidget(parent)
    , ui(new Ui::storyClass)  // Changed to storyClass
    , currentUserPhone_(currentUserPhone)
    , currentStoryIndex_(0)
{
    ui->setupUi(this);

    // Connect signals to slots
    connect(ui->createStoryBtn, &QPushButton::clicked,
        this, &story::onCreateStoryClicked);
    connect(ui->myStoriesList, &QListWidget::itemClicked,
        this, &story::onMyStorySelected);
    connect(ui->contactsStoriesList, &QListWidget::itemClicked,
        this, &story::onContactStorySelected);
    connect(ui->backBtn, &QPushButton::clicked,
        this, &story::onBackClicked);

    // Connect navigation buttons
    connect(ui->previousBtn, &QPushButton::clicked,
        this, &story::onPreviousClicked);
    connect(ui->nextBtn, &QPushButton::clicked,
        this, &story::onNextClicked);
    connect(ui->deleteBtn, &QPushButton::clicked,
        this, &story::onDeleteClicked);

    // Initialize
    clearStoryViewer();
    refreshStories();
}

story::~story()
{
    delete ui;
}

void story::refreshStories()
{
    // Purge expired stories
    FileManager::instance().purgeExpiredStoriesAll(24);

    // Reload the lists
    loadContactsStories();
    loadMyStories();
}

void story::loadContactsStories()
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

void story::loadMyStories()
{
    ui->myStoriesList->clear();

    // Get my stories
    auto myStories = FileManager::instance().getStoriesForUser(currentUserPhone_);

    if (!myStories.empty()) {
        // Add each story to the list
        int index = 0;
        for (const auto& storyItem : myStories) {
            QDateTime storyTime = QDateTime::fromSecsSinceEpoch(storyItem.createdAt);
            QString timeStr = storyTime.toString("hh:mm AP");
            QString itemText = QString("Story %1 - %2").arg(index + 1).arg(timeStr);

            auto* item = new QListWidgetItem(itemText, ui->myStoriesList);
            item->setData(Qt::UserRole, index);
            index++;
        }
    }
    else {
        ui->myStoriesList->addItem("No stories yet");
    }
}

void story::onCreateStoryClicked()
{
    // Simple create story dialog
    QString fileName = QFileDialog::getOpenFileName(this,
        "Select Story Image", QString(),
        "Images (*.png *.jpg *.jpeg *.gif *.bmp)");

    if (fileName.isEmpty()) return;

    // Get story text
    bool ok;
    QString text = QInputDialog::getText(this, "Story Caption",
        "Enter caption (optional):", QLineEdit::Normal, "", &ok);

    if (ok) {
        // Add story
        bool success = FileManager::instance().addStoryToUser(
            currentUserPhone_,
            fileName.toStdString(),
            text.toStdString()
        );

        if (success) {
            // Save to persist
            FileManager::instance().saveUsers(FileManager::instance().getUsers());
            QMessageBox::information(this, "Success", "Story posted!");
            refreshStories();
        }
        else {
            QMessageBox::warning(this, "Error", "Failed to post story.");
        }
    }
}

void story::onMyStorySelected(QListWidgetItem* item)
{
    if (!item) return;

    // Check if it's the "No stories" item
    if (item->text() == "No stories yet") return;

    // Load user's own stories
    currentStories_ = FileManager::instance().getStoriesForUser(currentUserPhone_);
    currentStoryOwner_ = currentUserPhone_;

    // Get selected index
    int index = item->data(Qt::UserRole).toInt();

    if (index >= 0 && index < static_cast<int>(currentStories_.size())) {
        currentStoryIndex_ = index;
        showStory(index);

        // Show delete button for own stories
        ui->deleteBtn->setVisible(true);
    }
}

void story::onContactStorySelected(QListWidgetItem* item)
{
    if (!item) return;

    // Check if it's the "No contacts" item
    if (item->text() == "No contacts with active stories") return;

    // Get phone number from item data
    QString phoneNum = item->data(Qt::UserRole).toString();

    // Find and load this contact's stories
    for (const auto& contactStory : contactsStories_) {
        if (QString::fromStdString(contactStory.first) == phoneNum) {
            currentStories_ = contactStory.second;
            currentStoryOwner_ = contactStory.first;
            currentStoryIndex_ = 0;
            showStory(0);

            // Hide delete button for others' stories
            ui->deleteBtn->setVisible(false);
            break;
        }
    }
}

void story::showStory(int index)
{
    if (index < 0 || index >= static_cast<int>(currentStories_.size())) return;

    currentStoryIndex_ = index;
    const auto& storyItem = currentStories_[index];

    // Update owner label
    auto& users = FileManager::instance().getUsers();
    auto userIt = users.find(currentStoryOwner_);
    QString ownerName = QString::fromStdString(currentStoryOwner_);
    if (userIt != users.end()) {
        ownerName = QString::fromStdString(userIt->second.getFullName());
    }
    ui->storyOwnerLabel->setText(QString("%1's Story (%2/%3)")
        .arg(ownerName)
        .arg(index + 1)
        .arg(static_cast<int>(currentStories_.size())));

    // Display story
    displayStory(storyItem);

    // Update navigation buttons
    ui->previousBtn->setEnabled(index > 0);
    ui->nextBtn->setEnabled(index < static_cast<int>(currentStories_.size()) - 1);
}

void story::displayStory(const FileManager::StoryDTO& storyItem)
{
    // Load and display image
    QPixmap pixmap(QString::fromStdString(storyItem.imagePath));
    if (!pixmap.isNull()) {
        // Scale to fit
        ui->storyImageLabel->setPixmap(pixmap.scaled(
            ui->storyImageLabel->size(),
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation
        ));
    }
    else {
        ui->storyImageLabel->setText("Image not found");
    }

    // Display text
    ui->storyTextLabel->setText(QString::fromStdString(storyItem.text));

    // Display time
    QDateTime storyTime = QDateTime::fromSecsSinceEpoch(storyItem.createdAt);
    ui->storyTimeLabel->setText(storyTime.toString("MMM d, hh:mm AP"));
}

void story::clearStoryViewer()
{
    ui->storyOwnerLabel->setText("Select a story to view");
    ui->storyImageLabel->clear();
    ui->storyImageLabel->setText("No story selected");
    ui->storyTextLabel->clear();
    ui->storyTimeLabel->clear();

    ui->previousBtn->setEnabled(false);
    ui->nextBtn->setEnabled(false);
    ui->deleteBtn->setVisible(false);
}

void story::onPreviousClicked()
{
    if (currentStoryIndex_ > 0) {
        showStory(currentStoryIndex_ - 1);
    }
}

void story::onNextClicked()
{
    if (currentStoryIndex_ < static_cast<int>(currentStories_.size()) - 1) {
        showStory(currentStoryIndex_ + 1);
    }
}

void story::onDeleteClicked()
{
    // Only allow deleting own stories
    if (currentStoryOwner_ != currentUserPhone_) return;

    if (currentStories_.empty() ||
        currentStoryIndex_ >= static_cast<int>(currentStories_.size())) return;

    // Confirm deletion
    QMessageBox::StandardButton reply = QMessageBox::question(this,
        "Delete Story",
        "Are you sure you want to delete this story?",
        QMessageBox::Yes | QMessageBox::No);

    if (reply != QMessageBox::Yes) return;

    // Get current story
    const auto& storyItem = currentStories_[currentStoryIndex_];

    // Delete from FileManager
    bool success = FileManager::instance().removeStoryFromUser(
        currentUserPhone_, storyItem.id);

    if (!success) {
        QMessageBox::warning(this, "Error", "Failed to delete story.");
        return;
    }

    // Save changes
    FileManager::instance().saveUsers(FileManager::instance().getUsers());

    // Refresh
    refreshStories();

    // Clear viewer if no more stories
    auto remainingStories = FileManager::instance().getStoriesForUser(currentUserPhone_);
    if (remainingStories.empty()) {
        clearStoryViewer();
        QMessageBox::information(this, "Stories", "All stories deleted.");
    }
}

void story::onBackClicked()
{
    emit backToChats();
}