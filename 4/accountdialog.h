#ifndef ACCOUNTDIALOG_H
#define ACCOUNTDIALOG_H

#include <QDialog>

class QLineEdit;

class AccountDialog : public QDialog {
    Q_OBJECT

public:
    AccountDialog(QWidget* parent = 0);

    QString getName() const;
    QString getPassword() const;
    QString getOrganization() const;
    QString getIndex() const;
    QString getRegion() const;
    QString getCity() const;
    QString getStreet() const;
    QString getHouse() const;
    QString getOffice() const;
    QString getPhoneCode() const;
    QString getPhoneNumber() const;
    QString getContactPerson() const;
    QString getEmail() const;

private slots:
    void slotAccept();

private:
    QLineEdit* nameEdit;
    QLineEdit* passwordEdit;
    QLineEdit* confirmEdit;
    QLineEdit* organizationEdit;
    QLineEdit* indexEdit;
    QLineEdit* regionEdit;
    QLineEdit* cityEdit;
    QLineEdit* streetEdit;
    QLineEdit* houseEdit;
    QLineEdit* officeEdit;
    QLineEdit* phoneCodeEdit;
    QLineEdit* phoneNumberEdit;
    QLineEdit* contactEdit;
    QLineEdit* emailEdit;
};

#endif
