#include "welcome.h"
#include "widget.h"
#include "MGraph.h"
#include "instruction.h"
#include "collectdata.h"
#include <QLabel>
#include <QVBoxLayout>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>

Welcome::Welcome(QWidget *parent):
    QWidget(parent) {
    this->setFixedSize(1000, 800);

    // Layout
    QVBoxLayout *vLayout = new QVBoxLayout(this);
    QLabel *label = new QLabel("Campus Navigation");

    QFont font = label->font();
    font.setBold(true);
    font.setPointSize(64);
    label->setFont(font);

    label->setAlignment(Qt::AlignCenter);
    vLayout->addWidget(label);

    QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect(this);
    label->setGraphicsEffect(effect);

    //Animation
    QPropertyAnimation *onAnimation = new QPropertyAnimation(effect, "opacity");
    onAnimation->setDuration(1000);
    onAnimation->setStartValue(0.0);
    onAnimation->setEndValue(1.0);

    QPropertyAnimation *offAnimation = new QPropertyAnimation(effect, "opacity");
    offAnimation->setDuration(1000);
    offAnimation->setStartValue(1.0);
    offAnimation->setEndValue(0.0);

    connect(onAnimation, &QPropertyAnimation::finished, [offAnimation]() { offAnimation->start(); });
    connect(offAnimation, &QPropertyAnimation::finished, this, &Welcome::onTimeout);
    onAnimation->start();

    setLayout(vLayout);
    setWindowTitle("Campus Navigation");
}

void Welcome::onTimeout() {
    this->hide();
    Widget *w = new Widget();
    w->show();
}
