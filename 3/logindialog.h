#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>

class QLineEdit;
class QPushButton;

class LoginDialog : public QDialog {
    Q_OBJECT

public:
    LoginDialog(const QString& message, QWidget* parent = 0);
    QString getLogin() const;
    QString getPassword() const;

private slots:
    void slotAccept();

private:
    QLineEdit* loginEdit;
    QLineEdit* passwordEdit;
    QPushButton* enterButton;
    QPushButton* cancelButton;
};

#endif
