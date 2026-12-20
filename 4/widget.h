#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>

class QTextEdit;

class Widget : public QWidget {
    Q_OBJECT

public:
    Widget(QWidget* parent = 0);

private slots:
    void slotFill();
    void slotSave();
    void slotLoad();

private:
    QTextEdit* textEdit;
};

#endif
