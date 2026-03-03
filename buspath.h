#ifndef BUSPATH_H
#define BUSPATH_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QPoint>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QWheelEvent>
#include "MGraph.h"
#include <QLineEdit>

class buspath : public QWidget {
public:
    buspath(QWidget *parent = nullptr);

private:
    QVector<QPointF> busPathPoints;
    QVector<QPointF> drawBusRoute(int startBusStop, int endBusStop);
};

#endif // BUSPATH_H
