#pragma once

#include <QWidget>
#include "ui_edit_profile.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QPixmap>
#include "User.h"
#include "FileManager.h"
#include "Login.h"
class edit_profile : public QWidget
{
	Q_OBJECT

public:
	edit_profile(QWidget *parent = nullptr);
	~edit_profile();
	void edit(const string photopath);
private:
	Ui::edit_profileClass ui;

private slots:
	void on_saved_clicked();
};
