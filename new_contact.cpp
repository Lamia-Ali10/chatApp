#include "new_contact.h"

new_contact::new_contact(QWidget* parent)
    : QWidget(parent)
{
    ui.setupUi(this);

    // Connect the save button
    connect(ui.save_contact, &QPushButton::clicked,
        this, &new_contact::on_save_contact_button_clicked);
}

new_contact::~new_contact()
{
}

void new_contact::add_newcontact(const string& phone, const string& firstName, const string& lastName) {

    auto& users = FileManager::instance().getUsers();

    // Check if the contact exists as a user
    if (users.find(phone) == users.end()) {
        QMessageBox::warning(this, "Error", "User with this phone number does not exist.");
        return;
    }

    // Check if current user exists
    if (users.find(m_currentUserPhone) == users.end()) {
        QMessageBox::warning(this, "Error", "Current user not found.");
        return;
    }

    if (users[m_currentUserPhone].searchContact(phone)) {
        QMessageBox::warning(this, "Error", "This contact is already in your list.");
        return;
    }
	/*Login loginOBJ(users);
	string currentuser = loginOBJ.getCurrentUserPhone();*/

    users[m_currentUserPhone].addContact(users[m_currentUserPhone].createContact(firstName, lastName, phone));


}
void new_contact::on_save_contact_button_clicked()
{
    string firstName = ui.first_name->text().toStdString();
    string lastName = ui.last_name->text().toStdString();
    string phoneNum = ui.phone_number->text().toStdString();

    // Validate inputs
    if (firstName.empty() || lastName.empty() || phoneNum.empty()) {
        QMessageBox::warning(this, "Error", "Please fill all fields.");
        return;
    }

    // Add contact
    add_newcontact(phoneNum, firstName, lastName);

    // Close the widget
    this->close();
}