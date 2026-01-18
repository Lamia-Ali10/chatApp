#pragma once
#include <QObject>
#include <QVector>
#include <QString>
#include "Story.h"

class StoryManager : public QObject {
    Q_OBJECT
public:
    static StoryManager* instance() {
        static StoryManager mgr;
        return &mgr;
    }

    
    bool isUserInContacts(const QString& currentUserID, const QString& storyPosterID) const {
       
        return false; 
    }

    void postStory(const QString& userID, const QString& text, const QString& photoPath = QString()) {
        Story* newStory = new Story();
        newStory->setUserID(userID);
        newStory->setText(text);
        newStory->setPhotoPath(photoPath);

        stories.push_back(newStory);
        emit storiesChanged();
    }

    QVector<Story*> getStories() const {
        return stories;
    }

signals:
    void storiesChanged();

private:
    StoryManager(QObject* parent = nullptr) : QObject(parent) {}
    ~StoryManager() {
        for (auto* story : stories) {
            delete story;
        }
    }

    QVector<Story*> stories;
};