#ifndef STORY_UI_H
#define STORY_UI_H

#include <QWidget>
#include <vector>
#include <string>
#include "FileManager.h"

QT_BEGIN_NAMESPACE
namespace Ui { class story_ui; }
QT_END_NAMESPACE

class story_ui : public QWidget
{
    Q_OBJECT

public:
    explicit story_ui(const std::string& currentUserPhone, QWidget* parent = nullptr);
    ~story_ui();

    void refreshStories();

signals:
    void backToChats();

private slots:
    void onCreateStoryClicked();
    void onMyStoriesClicked();
    void onContactStoryClicked();
    void onBackClicked();

private:
    void loadContactsStories();
    void updateMyStoriesButton();

private:
    Ui::story_ui* ui;
    std::string currentUserPhone_;
    std::vector<std::pair<std::string, std::vector<FileManager::StoryDTO>>> contactsStories_;
};

#endif // STORY_UI_H