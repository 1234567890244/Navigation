#include "instruction.h"
#include <QLabel>
#include <QVBoxLayout>

Instruction::Instruction(QWidget *parent) :
    QWidget(parent) {
    this->setFixedSize(400, 200);

    setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);

    // Layout
    QVBoxLayout *instrucLayout = new QVBoxLayout(this);

    // Label to show instructions of the direction
    instrucLabel = new QLabel("", this);
    instrucLabel->setStyleSheet("font-size: 24px; color: black");

    // Setting layout
    instrucLayout->addWidget(instrucLabel);
    instrucLayout->setAlignment(Qt::AlignCenter);
    setLayout(instrucLayout);
}

void Instruction::updateInstruc(QString &instruc) {
    instrucLabel->setText(instruc);
}
