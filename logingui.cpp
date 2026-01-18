#include "logingui.h"

logingui::logingui(QWidget* parent)
    : QMainWindow(parent),
    loginOBJ(FileManager::instance().getUsers())  // Initialize as member
{
    ui.setupUi(this);
}

logingui::~logingui()
{
}

void logingui::login(const QString& phone_num, const QString& password)
{
    if (phone_num.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Login Failed", "Please enter both phone number and password.");
        return;
    }

    // Get the users map from FileManager
    auto& users = FileManager::instance().getUsers();

    // Create a Login object with the users map
    Login loginObj(users);

    // Attempt login
    Login::LoginResult result = loginObj.loginUser(
        phone_num.toStdString(),
        password.toStdString()
    );

    // Handle result
    switch (result) {
    case Login::SUCCESS:
    {  // Add these braces!
        QMessageBox::information(this, "Login Successful", "Welcome back!");

        // Open main application window
        QtWidgetsApplication4* mainWindow = new QtWidgetsApplication4();
        mainWindow->setAttribute(Qt::WA_DeleteOnClose);
        mainWindow->setCurrentUser(phone_num);
        mainWindow->show();
        this->close();
        break;
    }

    case Login::INVALID_CREDENTIALS:
    {  // Add these braces!
        QMessageBox::warning(this, "Login Failed", "Invalid phone number or password.");
        break;
    }

    case Login::USER_NOT_FOUND:
    {  // Add these braces!
        QMessageBox::warning(this, "Login Failed", "User not found.");
        break;
    }
    }
}
void logingui::onLogin_click()
{
    QString phone_num = ui.phone_n->text();
    QString password = ui.password->text();
    login(phone_num, password);
}

void logingui::onRegister_click()
{
    Registrationgui* reg = new Registrationgui(this);
    reg->setAttribute(Qt::WA_DeleteOnClose);  // Auto-delete when closed
    reg->show();
    this->hide(); // Hide instead of close so we can come back
}