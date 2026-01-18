#pragma once

#include <QMainWindow>
#include "ui_Registrationgui.h"
#include "Registration.h"
#include "FileManager.h"
#include <QMessageBox>
#include <string>
#include <unordered_map>
class Registrationgui : public QMainWindow
{
	Q_OBJECT

public:
	Registrationgui(QWidget* parent = nullptr);
	~Registrationgui();
	void registerUser(const std::string& firstName,
		const std::string& lastName,
		const std::string& phoneNum,
		const std::string& password);
private:

	Ui::RegistrationcontClass ui;
private slots:
	void onSaveClicked();
};
