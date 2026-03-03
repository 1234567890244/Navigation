#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QPoint>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QWheelEvent>
#include "MGraph.h"
#include <QLineEdit>

using namespace std;

class Widget : public QWidget {
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseControl(QWheelEvent *event);
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    int inputStartText();
    int inputEndText();
    void searchLocation();
    void modifyStart(const QString &newStart);
    void modifyEnd(const QString &newEnd);
    void onSubmit();
    void pauseNavigation();
    void startNavigation();

private:
    QLineEdit *startLineEdit;
    QLineEdit *endLineEdit;
    QCompleter *startCompleter;
    QCompleter *endCompleter;
    QComboBox *startComboBox;
    QComboBox *endComboBox;
    QPushButton *searchButton;
    QPushButton *submitButton;
    QPushButton *startButton;
    QPushButton *pauseButton;
    QLabel *resultLabel;
    QLabel *arrowLabel;
    QLabel *instrucLabel;
    QGraphicsView *view;
    QGraphicsScene *scene;
    QGraphicsScene *itemScene;
    QGraphicsPixmapItem *pixmapItem;
    QPoint lastMousePos;
    MGraph G;
    QGraphicsPolygonItem *arrow;
    QTimer *timer;

    QVector<QPointF> pathPoints;
    QVector<QPointF> busPathPoints;
    QVector<QPointF> toBusPoints;
    QVector<QPointF> pedPoints;
    QPolygonF arrowHead;

    int currentPosition;
    int postPosition;
    int byBus;
    int loc;
    bool dragging = false;
    bool searchedStart = false;
    bool searchedEnd = false;
    bool isPaused = true;
    double scale;
    double finalAngle = atan2(-1, 0) * 180/M_PI;
    double preAngle = 0.0;
    const double minScale;
    const double maxScale;
    map<int, string> location;
    vector<int> passedNode;
    QString start;
    QString end;

    QVector<QPointF> drawBusRoute(int startBusStop, int endBusStop);
    QVector<QPointF> drawToBusRoute(int startPt, int endPt);
    QVector<QPointF> drawPedRoute(int startLoc, int endLoc);
    void drawRoute();
    void updateInstruc(QString &instruc);
};

#endif // WIDGET_H
