#include "Registrationgui.h"
#include "QtWidgetsApplication4.h"  

Registrationgui::Registrationgui(QWidget* parent)
	: QMainWindow(parent)
{
	ui.setupUi(this);
}
unordered_map<std::string, User>& m_users = FileManager::instance().getUsers();

Registrationgui::~Registrationgui()
{}
void Registrationgui::registerUser(const std::string& firstName,
	const std::string& lastName,
	const std::string& phoneNum,
	const std::string& password)
{
	Registration registration(m_users);


	Registration::RegistrationResult result = registration.registerUser(firstName, lastName, phoneNum, password);
	switch (result) {
	case Registration::SUCCESS:

		QMessageBox::information(this, "Success", "User registered successfully!");
		
		break;
	case Registration::INVALID_PHONE:
		QMessageBox::warning(this, "Error", "Invalid phone number.");
		break;
	case Registration::PHONE_ALREADY_EXISTS:
		QMessageBox::warning(this, "Error", "Phone number already exists.");
		break;
	case Registration::WEAK_PASSWORD:
		QMessageBox::warning(this, "Error", "Weak password.");
		break;
	case Registration::MISSING_REQUIRED_FIELDS:
		QMessageBox::warning(this, "Error", "Missing required fields.");
		break;
	default:
		break;
	}
}

void Registrationgui::onSaveClicked()
{
	// collect data from the line-edits
	string firstName = ui.f_name->text().toStdString();
	string lastName = ui.l_name->text().toStdString();
	string phoneNum = ui.phone->text().toStdString();
	string password = ui.password->text().toStdString();
	// call your existing function that needs strings
	registerUser(firstName, lastName, phoneNum, password);
}