#include "edit_profile.h"
#include "FileManager.h"
#include "Login.h"
#include <QStandardPaths>
#include <QFileDialog>
#include <QMessageBox>
#include <QPixmap>
#include <string>
#include <qregularexpression>


edit_profile::edit_profile(QWidget* parent)
	: QWidget(parent)
{
	ui.setupUi(this);
	auto& users = FileManager::instance().getUsers();
	const std::string phone = Login::getCurrentUserPhone();
	const std::string photopath = users[phone].getProfilePhotoPath();

	// Load photo
	QPixmap pix(QString::fromStdString(photopath));
	if (!pix.isNull())
		ui.p_photo->setPixmap(pix.scaled(100, 100, Qt::KeepAspectRatio, Qt::SmoothTransformation));

	// Now load name and bio
	refresh();   // <---- Important
}


edit_profile::~edit_profile()
{
}

void edit_profile::edit(const std::string& photopath)
{
	auto& users = FileManager::instance().getUsers(); // note the &
	const std::string phone = Login::getCurrentUserPhone();

	users[phone].setProfilePhoto(photopath);

	// Persist to users.json
	FileManager::instance().saveUsers(users);

	QPixmap pix(QString::fromStdString(photopath));
	if (!pix.isNull())
		ui.p_photo->setPixmap(pix.scaled(100, 100, Qt::KeepAspectRatio, Qt::SmoothTransformation));
}

void edit_profile::edit_image()
{
	const QString startDir = QStandardPaths::writableLocation(QStandardPaths::PicturesLocation);
	const QString filter = "Images (*.png *.jpg *.jpeg *.bmp *.gif *.webp .xpm);;All files ()";


	const QString fileName = QFileDialog::getOpenFileName(this, tr("Select Profile Image"), startDir, filter);
	if (fileName.isEmpty())
		return;

	QPixmap pix(fileName);
	if (pix.isNull()) {
		QMessageBox::warning(this, tr("Invalid image"), tr("The selected file is not a valid image."));
		return;
	}

	edit(fileName.toStdString());
}

void edit_profile::refresh()
{
	auto& users = FileManager::instance().getUsers();
	const std::string phone = Login::getCurrentUserPhone();
	auto it = users.find(phone);
	if (it == users.end()) {
		QMessageBox::warning(this, "Error", "User data not found");
		return;
	}

	const User& u = it->second;

	// Combine first and last name safely
	QString fullName;
	if (!u.getFirstName().empty())
		fullName += QString::fromStdString(u.getFirstName());
	if (!u.getLastName().empty()) {
		if (!fullName.isEmpty())
			fullName += " ";
		fullName += QString::fromStdString(u.getLastName());
	}

	ui.name->setText(fullName);
	ui.bio->setPlainText(QString::fromStdString(u.getAboutDescription()));
	ui.phonenum->setText(QString::fromStdString(u.getPhoneNumber()));
}

void edit_profile::on_saved()
{
	QMessageBox::warning(this, "Error", "Current user not found");
	auto& users = FileManager::instance().getUsers();
	const std::string phone = Login::getCurrentUserPhone();
	auto it = users.find(phone);
	users[phone].setAboutDescription(ui.bio->toPlainText().toStdString());

	if (it == users.end()) {
		QMessageBox::warning(this, "Error", "Current user not found");
		return;
	}
	User& u = it->second;

	QString name = ui.name->text().simplified();
	QString first, last;
	if (name.isEmpty()) {
		first.clear();
		last.clear();
	}
	else {
		QStringList parts = name.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
		first = parts.value(0);
		last = parts.mid(1).join(" ");
	}

	u.setFirstName(first.toStdString());
	u.setLastName(last.toStdString());

	u.setAboutDescription(ui.bio->toPlainText().toStdString());

	if (!FileManager::instance().saveUsers(users))
		QMessageBox::warning(this, "Error", "Failed to save profile");
	else {
		QMessageBox::information(this, "Saved", "Profile updated");
		refresh();
	}


}
