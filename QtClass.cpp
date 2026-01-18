#include "QtClass.h"
#include "ui_QtClass.h"
#include "StorySummaryWidget.h"
#include "StoryItemWidget.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QDebug>

static FriendStory toFriendStory(Story* story) {
    FriendStory fs;
    if (story) {
        fs.friendName = story->getUserID();
        fs.statusText = story->getText();
        fs.timestamp = "Just now";
        fs.statusPhoto = story->getPhoto();
    }
    return fs;
}

QtClass::QtClass(QWidget* parent)
    : QWidget(parent)
    , ui(new Ui::QtClass)
{
    ui->setupUi(this);

    connect(ui->attachButton, &QPushButton::clicked, this, &QtClass::onAttach);
    connect(ui->postButton, &QPushButton::clicked, this, &QtClass::onPost);
    connect(ui->listWidgetRecentUpdates, &QListWidget::itemClicked,
        this, &QtClass::onStoryListItemClicked);

    if (ui->photoStatusLabel)
        ui->photoStatusLabel->setText(tr("No photo attached"));

    m_mgr = StoryManager::instance();

    // Removed user initialization code that's now handled by your teammate

    connect(m_mgr, &StoryManager::storiesChanged,
        this, &QtClass::populateStoriesList);

    populateStoriesList();
}

QtClass::~QtClass()
{
    delete ui;
}

void QtClass::onAttach()
{
    QString fn = QFileDialog::getOpenFileName(
        this, tr("Attach photo"), QString(),
        tr("Images (*.png *.jpg *.jpeg *.bmp)"));

    if (!fn.isEmpty()) {
        m_file = fn;
        ui->photoStatusLabel->setText(tr("Photo attached: %1").arg(fn));
    }
}

void QtClass::onPost()
{
    qDebug() << "onPost called";
    if (!ui->textEdit->toPlainText().isEmpty()) {
        try {
            // Using Qt's QString throughout
            m_mgr->postStory(
                "You",
                ui->textEdit->toPlainText(),
                m_file
            );

            ui->textEdit->clear();
            ui->photoStatusLabel->setText(tr("No photo attached"));
            m_file.clear();
            qDebug() << "Story posted successfully";
        }
        catch (const std::exception& e) {
            qDebug() << "Exception in onPost: " << e.what();
        }
        catch (...) {
            qDebug() << "Unknown exception in onPost";
        }
    }
}

void QtClass::populateStoriesList()
{
    ui->listWidgetRecentUpdates->clear();

    // Assuming "You" is the current user
    QString currentUserID = "You";

    for (Story* story : m_mgr->getStories()) {
        // Check if the story poster is in the current user's contacts
        bool isContact = m_mgr->isUserInContacts(currentUserID, story->getUserID());

        auto fs = toFriendStory(story);
        auto item = new QListWidgetItem(ui->listWidgetRecentUpdates);
        auto widget = new StorySummaryWidget(ui->listWidgetRecentUpdates);

        widget->setData(fs.friendName, fs.friendPhoto, fs.timestamp);

        // Optional: Style differently based on contact status
        if (!isContact && story->getUserID() != currentUserID) {
            widget->nameLabel->setStyleSheet("color: gray;");
        }

        item->setSizeHint(widget->sizeHint());
        ui->listWidgetRecentUpdates->setItemWidget(item, widget);
    }
}

void QtClass::onStoryListItemClicked(QListWidgetItem* item)
{
    if (!item) return;

    auto widget = qobject_cast<StorySummaryWidget*>(
        ui->listWidgetRecentUpdates->itemWidget(item));

    if (widget) {
        int index = ui->listWidgetRecentUpdates->row(item);
        auto stories = m_mgr->getStories();

        if (index >= 0 && index < stories.size()) {
            Story* story = stories[index];

            // Clear existing widgets
            QLayoutItem* child;
            while ((child = ui->rightLayout->takeAt(0)) != nullptr) {
                if (child->widget()) {
                    delete child->widget();
                }
                delete child;
            }

            // Create story container
            QWidget* storyContainer = new QWidget(ui->rightWidget);
            QVBoxLayout* storyLayout = new QVBoxLayout(storyContainer);

            // Name of the user who posted
            QLabel* nameLabel = new QLabel(story->getUserID());
            QFont nameFont = nameLabel->font();
            nameFont.setBold(true);
            nameFont.setPointSize(14);
            nameLabel->setFont(nameFont);
            storyLayout->addWidget(nameLabel);

            // Time posted
            QLabel* timeLabel = new QLabel("Posted just now");
            timeLabel->setStyleSheet("color: gray; font-style: italic;");
            storyLayout->addWidget(timeLabel);

            // Divider
            QFrame* line = new QFrame();
            line->setFrameShape(QFrame::HLine);
            line->setFrameShadow(QFrame::Sunken);
            storyLayout->addWidget(line);

            // Story text
            QLabel* textLabel = new QLabel(story->getText());
            textLabel->setWordWrap(true);
            textLabel->setStyleSheet("font-size: 14px; margin: 10px 0;");
            storyLayout->addWidget(textLabel);

            // Story photo (if any)
            if (!story->getPhoto().isNull()) {
                QLabel* photoLabel = new QLabel();
                photoLabel->setPixmap(story->getPhoto().scaled(
                    ui->rightWidget->width() - 40,
                    400,
                    Qt::KeepAspectRatio,
                    Qt::SmoothTransformation
                ));
                photoLabel->setAlignment(Qt::AlignCenter);
                photoLabel->setStyleSheet("margin: 10px 0;");
                storyLayout->addWidget(photoLabel);
            }

            // Add stretch to push everything to the top
            storyLayout->addStretch();

            // Add to the right layout
            ui->rightLayout->addWidget(storyContainer);
        }
    }
}