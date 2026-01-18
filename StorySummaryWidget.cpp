#include "StorySummaryWidget.h"
#include <QHBoxLayout>
#include <QVBoxLayout>

StorySummaryWidget::StorySummaryWidget(QWidget* parent)
    : QWidget(parent)
{
    setupUI();
}

StorySummaryWidget::~StorySummaryWidget()
{
}

void StorySummaryWidget::setupUI()
{
    QHBoxLayout* mainLayout = new QHBoxLayout(this);

    photoLabel = new QLabel(this);
    photoLabel->setMinimumSize(40, 40);
    mainLayout->addWidget(photoLabel);

    QVBoxLayout* textLayout = new QVBoxLayout();
    nameLabel = new QLabel(this);
    timeLabel = new QLabel(this);

    textLayout->addWidget(nameLabel);
    textLayout->addWidget(timeLabel);

    mainLayout->addLayout(textLayout);
    setLayout(mainLayout);
}

void StorySummaryWidget::setData(const QString& name, const QPixmap& photo, const QString& time)
{
    nameLabel->setText(name);
    timeLabel->setText(time);

    if (!photo.isNull()) {
        photoLabel->setPixmap(photo.scaled(40, 40, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
}