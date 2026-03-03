#ifndef INSTRUCTION_H
#define INSTRUCTION_H

#include <QWidget>
#include <QLabel>

using namespace std;

class Instruction : public QWidget {
    Q_OBJECT
public:
    Instruction(QWidget *parent = nullptr);
    void updateInstruc(QString &instruc);

private:
    QLabel *instrucLabel;
};

#endif // INSTRUCTION_H
