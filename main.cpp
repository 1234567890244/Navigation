#include <QApplication>
#include "welcome.h"
#include <iostream>

using namespace std;

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Welcome wel;
    wel.show();
    return a.exec();
}
