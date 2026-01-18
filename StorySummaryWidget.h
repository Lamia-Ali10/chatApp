#pragma once
#include <QWidget>
#include <QLabel>

class StorySummaryWidget : public QWidget {
    Q_OBJECT
public:
    explicit StorySummaryWidget(QWidget* parent = nullptr);
    ~StorySummaryWidget();

    void setData(const QString& name, const QPixmap& photo, const QString& time);

    QLabel* nameLabel;
    QLabel* timeLabel;
    QLabel* photoLabel;

private:
    void setupUI();
};