#include "StoryItemWidget.h"
#include <QVBoxLayout>

StoryItemWidget::StoryItemWidget(QWidget* parent) : QWidget(parent)
{
    nameLabel = new QLabel(this);
    textLabel = new QLabel(this);
    photoLabel = new QLabel(this);
    timeLabel = new QLabel(this);

    photoLabel->setScaledContents(true);
    photoLabel->setMaximumSize(400, 400);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(nameLabel);
    layout->addWidget(textLabel);
    layout->addWidget(photoLabel);
    layout->addWidget(timeLabel);
}

void StoryItemWidget::setStatusData(const QString& userName, const QString& text,
    const QPixmap& photo, const QString& time)
{
    nameLabel->setText(userName);
    textLabel->setText(text);
    photoLabel->setPixmap(photo);
    timeLabel->setText(time);
}