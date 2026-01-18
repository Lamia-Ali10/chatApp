#pragma once

#include <QWidget>
#include "ui_story.h"
#include "FileManager.h"
#include <vector>
#include <string>
#include <cstdint>

QT_BEGIN_NAMESPACE
class QListWidgetItem;
QT_END_NAMESPACE

namespace Ui {
    class storyClass;  // Change this to match your UI file
}

class story : public QWidget
{
    Q_OBJECT

public:
    story(const std::string& currentUserPhone, QWidget* parent = nullptr);
    ~story();

    void refreshStories();

signals:
    void backToChats();

private slots:
    // Main buttons
    void onCreateStoryClicked();
    void onBackClicked();

    // For list selection
    void onMyStorySelected(QListWidgetItem* item);
    void onContactStorySelected(QListWidgetItem* item);

    // For navigation
    void onPreviousClicked();
    void onNextClicked();
    void onDeleteClicked();

private:
    // Helper functions
    void showStory(int index);
    void displayStory(const FileManager::StoryDTO& story);
    void clearStoryViewer();
    void loadMyStories();
    void loadContactsStories();

private:
    Ui::storyClass* ui;  // Changed to storyClass

    // User data
    std::string currentUserPhone_;

    // Story data
    std::vector<std::pair<std::string, std::vector<FileManager::StoryDTO>>> contactsStories_;
    std::vector<FileManager::StoryDTO> currentStories_;
    int currentStoryIndex_;
    std::string currentStoryOwner_;
};