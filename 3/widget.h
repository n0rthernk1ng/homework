#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>

class QLabel;

class Widget : public QWidget {
    Q_OBJECT

public:
    Widget(QWidget* parent = 0);

private slots:
    void slotLogin();
    void slotLogout();

private:
    QString login;
    QString password;
    QLabel* infoLabel;
};

#endif
