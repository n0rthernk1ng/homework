#include "accountdialog.h"

#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QMessageBox>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>

AccountDialog::AccountDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle("Учетная запись");

    nameEdit = new QLineEdit;
    passwordEdit = new QLineEdit;
    passwordEdit->setEchoMode(QLineEdit::Password);
    confirmEdit = new QLineEdit;
    confirmEdit->setEchoMode(QLineEdit::Password);
    organizationEdit = new QLineEdit;
    indexEdit = new QLineEdit;
    regionEdit = new QLineEdit;
    cityEdit = new QLineEdit;
    streetEdit = new QLineEdit;
    houseEdit = new QLineEdit;
    officeEdit = new QLineEdit;
    phoneCodeEdit = new QLineEdit;
    phoneNumberEdit = new QLineEdit;
    contactEdit = new QLineEdit;
    emailEdit = new QLineEdit;

    QGridLayout* grid = new QGridLayout;
    grid->addWidget(new QLabel("Имя:"), 0, 0);
    grid->addWidget(nameEdit, 0, 1);
    grid->addWidget(new QLabel("Новый пароль:"), 1, 0);
    grid->addWidget(passwordEdit, 1, 1);
    grid->addWidget(new QLabel("Подтверждение:"), 2, 0);
    grid->addWidget(confirmEdit, 2, 1);
    grid->addWidget(new QLabel("Организация:"), 3, 0);
    grid->addWidget(organizationEdit, 3, 1);
    grid->addWidget(new QLabel("Адрес:"), 4, 0);
    grid->addWidget(new QLabel("Индекс:"), 5, 0);
    grid->addWidget(indexEdit, 5, 1);
    grid->addWidget(new QLabel("Область:"), 6, 0);
    grid->addWidget(regionEdit, 6, 1);
    grid->addWidget(new QLabel("Город:"), 7, 0);
    grid->addWidget(cityEdit, 7, 1);
    grid->addWidget(new QLabel("Улица:"), 8, 0);
    grid->addWidget(streetEdit, 8, 1);
    grid->addWidget(new QLabel("Дом:"), 9, 0);
    grid->addWidget(houseEdit, 9, 1);
    grid->addWidget(new QLabel("Офис:"), 10, 0);
    grid->addWidget(officeEdit, 10, 1);
    grid->addWidget(new QLabel("Телефон:"), 11, 0);
    grid->addWidget(new QLabel("Код:"), 12, 0);
    grid->addWidget(phoneCodeEdit, 12, 1);
    grid->addWidget(new QLabel("Номер:"), 13, 0);
    grid->addWidget(phoneNumberEdit, 13, 1);
    grid->addWidget(new QLabel("Контактное лицо:"), 14, 0);
    grid->addWidget(contactEdit, 14, 1);
    grid->addWidget(new QLabel("E-mail:"), 15, 0);
    grid->addWidget(emailEdit, 15, 1);

    QPushButton* okButton = new QPushButton("Готово");
    QPushButton* cancelButton = new QPushButton("Отмена");

    QHBoxLayout* buttonLayout = new QHBoxLayout;
    buttonLayout->addStretch();
    buttonLayout->addWidget(okButton);
    buttonLayout->addWidget(cancelButton);
    buttonLayout->addStretch();

    QVBoxLayout* mainLayout = new QVBoxLayout;
    mainLayout->addLayout(grid);
    mainLayout->addLayout(buttonLayout);

    setLayout(mainLayout);

    connect(okButton, SIGNAL(clicked()), this, SLOT(slotAccept()));
    connect(cancelButton, SIGNAL(clicked()), this, SLOT(reject()));
}

QString AccountDialog::getName() const
{
    return nameEdit->text();
}

QString AccountDialog::getPassword() const
{
    return passwordEdit->text();
}

QString AccountDialog::getOrganization() const
{
    return organizationEdit->text();
}

QString AccountDialog::getIndex() const
{
    return indexEdit->text();
}

QString AccountDialog::getRegion() const
{
    return regionEdit->text();
}

QString AccountDialog::getCity() const
{
    return cityEdit->text();
}

QString AccountDialog::getStreet() const
{
    return streetEdit->text();
}

QString AccountDialog::getHouse() const
{
    return houseEdit->text();
}

QString AccountDialog::getOffice() const
{
    return officeEdit->text();
}

QString AccountDialog::getPhoneCode() const
{
    return phoneCodeEdit->text();
}

QString AccountDialog::getPhoneNumber() const
{
    return phoneNumberEdit->text();
}

QString AccountDialog::getContactPerson() const
{
    return contactEdit->text();
}

QString AccountDialog::getEmail() const
{
    return emailEdit->text();
}

void AccountDialog::slotAccept()
{
    if (nameEdit->text().isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите имя");
        return;
    }
    if (passwordEdit->text() != confirmEdit->text()) {
        QMessageBox::warning(this, "Ошибка", "Пароль и подтверждение не совпадают");
        return;
    }
    accept();
}
