#include "widget.h"
#include "accountdialog.h"

#include <QTextEdit>
#include <QPushButton>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QHBoxLayout>
#include <QVBoxLayout>

Widget::Widget(QWidget* parent)
    : QWidget(parent)
{
    setWindowTitle("Учетная запись");

    textEdit = new QTextEdit;

    QPushButton* fillButton = new QPushButton("Заполнить учетную запись");
    QPushButton* saveButton = new QPushButton("Сохранить в файл");
    QPushButton* loadButton = new QPushButton("Загрузить из файла");

    QHBoxLayout* buttonLayout = new QHBoxLayout;
    buttonLayout->addWidget(fillButton);
    buttonLayout->addWidget(saveButton);
    buttonLayout->addWidget(loadButton);

    QVBoxLayout* mainLayout = new QVBoxLayout;
    mainLayout->addWidget(textEdit);
    mainLayout->addLayout(buttonLayout);

    setLayout(mainLayout);

    connect(fillButton, SIGNAL(clicked()), this, SLOT(slotFill()));
    connect(saveButton, SIGNAL(clicked()), this, SLOT(slotSave()));
    connect(loadButton, SIGNAL(clicked()), this, SLOT(slotLoad()));
}

void Widget::slotFill()
{
    AccountDialog dialog(this);
    if (dialog.exec() == QDialog::Rejected)
        return;

    QString text;
    text += "Имя: " + dialog.getName() + "\n";
    text += "Пароль: " + dialog.getPassword() + "\n";
    text += "Организация: " + dialog.getOrganization() + "\n";
    text += "Адрес: индекс " + dialog.getIndex() + ", область " + dialog.getRegion()
        + ", город " + dialog.getCity() + ", улица " + dialog.getStreet()
        + ", дом " + dialog.getHouse() + ", офис " + dialog.getOffice() + "\n";
    text += "Телефон: (" + dialog.getPhoneCode() + ") " + dialog.getPhoneNumber() + "\n";
    text += "Контактное лицо: " + dialog.getContactPerson() + "\n";
    text += "E-mail: " + dialog.getEmail() + "\n";

    textEdit->setPlainText(text);
}

void Widget::slotSave()
{
    QFile file("account.txt");
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось открыть файл");
        return;
    }
    QTextStream out(&file);
    out << textEdit->toPlainText();
    file.close();
    QMessageBox::information(this, "Сохранение", "Данные сохранены в файл");
}

void Widget::slotLoad()
{
    QFile file("account.txt");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось открыть файл");
        return;
    }
    QTextStream in(&file);
    textEdit->setPlainText(in.readAll());
    file.close();
}
