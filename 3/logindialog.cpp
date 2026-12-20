#include "logindialog.h"

#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>

LoginDialog::LoginDialog(const QString& message, QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle("Вход в систему");

    QLabel* messageLabel = new QLabel(message);
    QLabel* loginLabel = new QLabel("Пользователь:");
    QLabel* passwordLabel = new QLabel("Пароль:");

    loginEdit = new QLineEdit;
    passwordEdit = new QLineEdit;
    passwordEdit->setEchoMode(QLineEdit::Password);

    enterButton = new QPushButton("Вход");
    cancelButton = new QPushButton("Отмена");

    QHBoxLayout* buttonLayout = new QHBoxLayout;
    buttonLayout->addStretch();
    buttonLayout->addWidget(enterButton);
    buttonLayout->addWidget(cancelButton);
    buttonLayout->addStretch();

    QVBoxLayout* mainLayout = new QVBoxLayout;
    mainLayout->addWidget(messageLabel);
    mainLayout->addWidget(loginLabel);
    mainLayout->addWidget(loginEdit);
    mainLayout->addWidget(passwordLabel);
    mainLayout->addWidget(passwordEdit);
    mainLayout->addLayout(buttonLayout);

    setLayout(mainLayout);

    connect(enterButton, SIGNAL(clicked()), this, SLOT(slotAccept()));
    connect(cancelButton, SIGNAL(clicked()), this, SLOT(reject()));
}

QString LoginDialog::getLogin() const
{
    return loginEdit->text();
}

QString LoginDialog::getPassword() const
{
    return passwordEdit->text();
}

void LoginDialog::slotAccept()
{
    if (loginEdit->text().isEmpty() || passwordEdit->text().isEmpty())
        return;
    accept();
}
