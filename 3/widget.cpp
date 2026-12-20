#include "widget.h"
#include "logindialog.h"

#include <QLabel>
#include <QPushButton>
#include <QMessageBox>
#include <QHBoxLayout>
#include <QVBoxLayout>

Widget::Widget(QWidget* parent)
    : QWidget(parent)
{
    setWindowTitle("Widget");

    login = "Admin";
    password = "12345";

    QPushButton* loginButton = new QPushButton("Войти в систему");
    QPushButton* logoutButton = new QPushButton("Выйти");

    infoLabel = new QLabel("Вы не вошли в систему. Нажмите кнопку входа.");

    QHBoxLayout* buttonLayout = new QHBoxLayout;
    buttonLayout->addStretch();
    buttonLayout->addWidget(loginButton);
    buttonLayout->addStretch();
    buttonLayout->addWidget(logoutButton);
    buttonLayout->addStretch();

    QVBoxLayout* mainLayout = new QVBoxLayout;
    mainLayout->addWidget(infoLabel);
    mainLayout->addLayout(buttonLayout);

    setLayout(mainLayout);

    connect(loginButton, SIGNAL(clicked()), this, SLOT(slotLogin()));
    connect(logoutButton, SIGNAL(clicked()), this, SLOT(slotLogout()));
}

void Widget::slotLogin()
{
    while (true) {
        LoginDialog dialog("Введите логин и пароль", this);
        if (dialog.exec() == QDialog::Rejected)
            break;
        if (dialog.getLogin() == login && dialog.getPassword() == password) {
            infoLabel->setText("Пользователь: " + login);
            break;
        }
        QMessageBox::warning(this, "Ошибка", "Неверный логин или пароль");
    }
}

void Widget::slotLogout()
{
    infoLabel->setText("Вы не вошли в систему. Нажмите кнопку входа.");
}
