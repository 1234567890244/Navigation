#ifndef WELCOME_H
#define WELCOME_H

#include "MGraph.h"
#include "widget.h"
#include "instruction.h"
#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QTimer>

using namespace std;

class Welcome : public QWidget {
    Q_OBJECT
public:
    Welcome(QWidget *parent = nullptr);

private slots:
    void onTimeout();

private:
    QTimer *timer;
};

#endif // WELCOME_H
