#pragma once
#include <QWidget>
#include <QLabel>

class StoryItemWidget : public QWidget {
    Q_OBJECT
public:
    explicit StoryItemWidget(QWidget* parent = nullptr);
    void setStatusData(const QString& userName, const QString& text,
        const QPixmap& photo, const QString& time);

private:
    QLabel* nameLabel;
    QLabel* textLabel;
    QLabel* photoLabel;
    QLabel* timeLabel;
};
