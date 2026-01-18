#pragma once
#include <QWidget>
#include <QListWidgetItem>
#include <QPixmap>
#include "Story.h"
#include "StoryManager.h"

namespace Ui {
    class QtClass;
}

struct FriendStory {
    QString friendName;
    QPixmap friendPhoto;
    QString timestamp;
    QString statusText;
    QPixmap statusPhoto;
};

class QtClass : public QWidget {
    Q_OBJECT

public:
    explicit QtClass(QWidget* parent = nullptr);
    ~QtClass();

private slots:
    void onAttach();
    void onPost();
    void onStoryListItemClicked(QListWidgetItem* item);

private:
    void populateStoriesList();
    Ui::QtClass* ui;
    QString m_file;
    StoryManager* m_mgr;
};