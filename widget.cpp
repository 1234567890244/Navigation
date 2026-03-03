#include "widget.h"
#include "welcome.h"
#include "collectdata.h"
#include "Dijkstra.h"
#include "fuzzy_search.h"
#include <algorithm>
#include <QAction>
#include <QCompleter>
#include <QComboBox>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QSpacerItem>
#include <QScrollBar>
#include <QMessageBox>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QWheelEvent>
#include <QGraphicsItem>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QPixmap>
#include <QString>
#include <QStringList>
#include <QStringListModel>
#include <QTimer>
#include <QTransform>
#include <QPen>
#include <QVector>


using namespace std;

Widget::Widget(QWidget *parent) :
    QWidget(parent), scale(1.0), minScale(0.26), maxScale(5.0) {
        this->setFixedSize(1000, 800);

        // Scene
        view = new QGraphicsView(this);
        scene = new QGraphicsScene(this);

        view->setScene(scene);

        view->setRenderHint(QPainter::Antialiasing);
        view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
        view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
        view->setFixedSize(1000, 700);

        // Map
        QPixmap campusMap("/Users/administrator/Desktop/Navigation/campus_map.png");
        if (campusMap.isNull()) {
            qDebug() << "Failed to load image."; // if missing image
            return;
        }

        // Search items
        location = generatePlaces();
        QStringList locationSet;
        for (auto &l : location) {
            locationSet << QString::fromStdString(l.second);
        }

        // Add to scene
        pixmapItem = new QGraphicsPixmapItem(campusMap);
        scene->addItem(pixmapItem);
        scene->setSceneRect(pixmapItem->boundingRect());

        // // Plugins
        // // Input box for starting point
        // startLineEdit = new QLineEdit(this);
        // startLineEdit->setPlaceholderText("Starting point:");
        // startLineEdit->setFixedSize(200, 20);

        // // Input box for destination
        // endLineEdit = new QLineEdit(this);
        // endLineEdit->setPlaceholderText("Destination:");
        // endLineEdit->setFixedSize(200, 20);

        // startCompleter = new QCompleter(locationSet, this);
        // startCompleter->setCaseSensitivity(Qt::CaseInsensitive);
        // startCompleter->setCompletionMode(QCompleter::PopupCompletion);
        // startLineEdit->setCompleter(startCompleter);

        // endCompleter = new QCompleter(locationSet, this);
        // endCompleter->setCaseSensitivity(Qt::CaseInsensitive);
        // endCompleter->setCompletionMode(QCompleter::PopupCompletion);
        // endLineEdit->setCompleter(endCompleter);

        // Drop down search box
        startComboBox = new QComboBox(this);
        startComboBox->setEditable(true);
        startComboBox->setDuplicatesEnabled(false);
        startComboBox->addItems(locationSet);
        startComboBox->setCurrentText("");

        endComboBox = new QComboBox(this);
        endComboBox->setEditable(true);
        endComboBox->setDuplicatesEnabled(false);
        endComboBox->addItems(locationSet);
        endComboBox->setCurrentText("");

        arrowLabel = new QLabel("--------------->", this);
        // arrowLabel->setFixedWidth(100);

        searchButton = new QPushButton("Search", this);
        // searchButton->setFixedWidth(100);

        submitButton = new QPushButton("Submit", this);
        // submitButton->setFixedWidth(100);
        submitButton->setEnabled(false);

        startButton = new QPushButton("Start", this);
        // startButton->setFixedWidth(100);
        startButton->setEnabled(false);

        pauseButton = new QPushButton("Pause", this);
        // pauseButton->setFixedWidth(100);
        pauseButton->setEnabled(false);

        resultLabel = new QLabel("", this);
        // resultLabel->setFixedSize(1400, 50);

        instrucLabel = new QLabel("", this);
        // instrucLabel->setFixedSize(1400, 50);

        timer = new QTimer(this);

        // Layout
        QVBoxLayout *mainLayout = new QVBoxLayout(this);
        QVBoxLayout *outputLayout = new QVBoxLayout();
        QHBoxLayout *inputLayout = new QHBoxLayout();

        // inputLayout->addWidget(startLineEdit);
        inputLayout->addWidget(startComboBox);
        inputLayout->addWidget(arrowLabel);
        // inputLayout->addWidget(endLineEdit);
        inputLayout->addWidget(endComboBox);
        inputLayout->addWidget(searchButton);
        inputLayout->addWidget(submitButton);
        inputLayout->addWidget(startButton);
        inputLayout->addWidget(pauseButton);

        outputLayout->addLayout(inputLayout);
        outputLayout->addWidget(resultLabel);
        outputLayout->addWidget(instrucLabel);

        mainLayout->addLayout(outputLayout);
        mainLayout->addWidget(view);
        mainLayout->setSpacing(0);

        setLayout(mainLayout);
        setWindowTitle("Campus Navigation");

        // connection
        // connect(startLineEdit, &QLineEdit::textChanged, this, &Widget::inputStartText);
        // connect(endLineEdit, &QLineEdit::textChanged, this, &Widget::inputEndText);
        connect(startComboBox, &QComboBox::editTextChanged, this, &Widget::modifyStart);
        connect(endComboBox, &QComboBox::editTextChanged, this, &Widget::modifyEnd);
        connect(searchButton, &QPushButton::clicked, this, &Widget::searchLocation);
        connect(submitButton, &QPushButton::clicked, this, &Widget::onSubmit);
        connect(startButton, &QPushButton::clicked, this, &Widget::startNavigation);
        connect(timer, &QTimer::timeout, this, &Widget::startNavigation);
        connect(pauseButton, &QPushButton::clicked, this, &Widget::pauseNavigation);

        this->adjustSize();

        // Mouse event
        setMouseTracking(true);

        // Fill graph
        fillGraph(G);
    }

void Widget::drawRoute() {
    pathPoints.clear();
    submitButton->setEnabled(false);

    // Clear the path & arrow
    for (auto item : scene->items()) {
        if (item->type() == QGraphicsLineItem::Type || item->type() == QGraphicsPolygonItem::Type || item->type() == QGraphicsEllipseItem::Type) {
            scene->removeItem(item);
            delete item;
        }
    }

    // Reset the angle
    pixmapItem->setRotation(atan2(0, 0) * 180/M_PI);

    // Generate path
    for (int i = 0; i < passedNode.size(); i++) {
        double xLabel = G.xLabel[passedNode[i]];
        double yLabel = G.yLabel[passedNode[i]];
        pathPoints.append(QPointF(xLabel, yLabel));
        if (i < passedNode.size() - 1) {
            if (G.campusBus[passedNode[i]][passedNode[i+1]] == true) {
                pathPoints.append(drawBusRoute(passedNode[i], passedNode[i+1]));
            } else if ((passedNode[i] < 39 && passedNode[i+1] >= 39) || (passedNode[i+1] < 39 && passedNode[i] >= 39)) {
                pathPoints.append(drawToBusRoute(passedNode[i], passedNode[i+1]));
            } else if (passedNode[i] < 39 && passedNode[i+1] < 39) {
                pathPoints.append(drawPedRoute(passedNode[i], passedNode[i+1]));
            }
        }
    }

    if (pathPoints.size() < 2) {
        return;
    }

    // Draw path
    QPen pen;
    pen.setColor(Qt::darkBlue);
    pen.setWidth(5);

    for (int i = 0; i < pathPoints.size() - 1; ++i) {
        if (pathPoints[i] != pathPoints[i+1]) {
            scene->addLine(QLineF(pathPoints[i], pathPoints[i + 1]), pen);
        }
    }
    qDebug() << pathPoints;

    // Draw locations
    QPen dotPen;
    QBrush dotBrush(Qt::yellow);

    dotPen.setColor(Qt::yellow);
    dotPen.setWidth(0);

    for (int i = 0; i < passedNode.size(); ++i) {
        scene->addEllipse(G.xLabel[passedNode[i]]-5, G.yLabel[passedNode[i]]-5, 10, 10, dotPen, dotBrush);
    }

    // Draw arrow
    QPolygonF arrowHead;
    arrowHead << QPointF(-20, 10) << QPointF(0, 0) << QPointF(-20, -10); // Shape of the arrow
    arrow = new QGraphicsPolygonItem(arrowHead);
    arrow->setBrush(Qt::darkRed);
    if (pathPoints.size() > 1) {
        arrow->setRotation(atan2((pathPoints[1] - pathPoints[0]).y(), (pathPoints[1] - pathPoints[0]).x()) * 180/M_PI);
    }
    scene->addItem(arrow);

    if (!pathPoints.isEmpty()) {
        view->centerOn(pathPoints[0]);
        startButton->setEnabled(true);
        pauseButton->setEnabled(true);
        arrow->setPos(pathPoints[0]);
        currentPosition = 0;
        postPosition = 1;
    }
}

QVector<QPointF> Widget::drawPedRoute(int startLoc, int endLoc) {
    pedPoints.clear();
    // Pedestrian route
    // Apartment <-> Minerva
    if (startLoc == 8 && endLoc == 9 || startLoc == 9 && endLoc == 8) {
        pedPoints.append(QPointF(840, 720));
    }
    // 7th <-> Apartment
    if (startLoc == 6 && endLoc == 8 || startLoc == 8 && endLoc == 6) {

        // 7th -> Apartment
        pedPoints.append(QPointF(704, 853));
        pedPoints.append(QPointF(720, 815));
        pedPoints.append(QPointF(736, 795));

        // Apartment -> 7th
        if (startLoc == 8 && endLoc == 6) {
            std::reverse(pedPoints.begin(), pedPoints.end());
        }
    }

    // Staff residence <-> Apartment
    if (startLoc == 7 && endLoc == 8 || startLoc == 8 && endLoc == 7) {

        // Staff residence -> Apartment
        pedPoints.append(QPointF(673, 838));
        pedPoints.append(QPointF(724, 752));
        pedPoints.append(QPointF(777, 722));

        // Apartment -> Staff residence
        if (startLoc == 8 && endLoc == 7) {
            std::reverse(pedPoints.begin(), pedPoints.end());
        }
    }

    // Muse <-> Service Center
    if (startLoc == 3 && endLoc == 4 || startLoc == 4 && endLoc == 3) {
        pedPoints.append(QPointF(1097, 1231));
    }

    // Diligentia <-> Service Center
    if (startLoc == 2 && endLoc == 4 || startLoc == 4 && endLoc == 2) {

        // Diligentia -> Service Center
        pedPoints.append(QPointF(1125, 1286));
        pedPoints.append(QPointF(1097, 1231));

        // Service Center -> Diligentia
        if (startLoc == 4 && endLoc == 2) {
            std::reverse(pedPoints.begin(), pedPoints.end());
        }
    }

    // North Gate <-> Service Center
    if (startLoc == 5 && endLoc == 4 || startLoc == 4 && endLoc == 5) {

        // North Gate -> Service Center
        pedPoints.append(QPointF(1036, 995));
        pedPoints.append(QPointF(958, 1068));

        // Service Center -> North Gate
        if (startLoc == 4 && endLoc == 5) {
            std::reverse(pedPoints.begin(), pedPoints.end());
        }
    }

    qDebug()<<G.arcs[4][5];

    // set4
    // 10
    // East Gate <-> LW Hall: Straight Line

    // 11
    // LW Hall <-> Shaw Conference
    if ((startLoc == 11 && endLoc == 12) || (startLoc == 12 && endLoc == 11)) {
        pedPoints.append(QPointF(4199, 1030));
    }

    // LW Hall <-> Administration
    if ((startLoc == 11 && endLoc == 13) || (startLoc == 13 && endLoc == 11)) {

        // LW Hall -> Administration
        pedPoints.append(QPointF(4199, 1030));
        pedPoints.append(QPointF(4140, 1102));
        pedPoints.append(QPointF(4136, 1122));

        // Administration -> LW Hall
        if (startLoc == 13 && endLoc == 11) {
            std::reverse(pedPoints.begin(), pedPoints.end());
        }
    }

    // LW Hall <-> TX
    if ((startLoc == 11 && endLoc == 14) || (startLoc == 14 && endLoc == 11)) {
        pedPoints.append(QPointF(4362, 978));
    }

    // 12
    // Shaw Conference <-> Administration
    if ((startLoc == 12 && endLoc == 13) || (startLoc == 13 && endLoc == 12)) {

        // Shaw Conference -> Administration
        pedPoints.append(QPointF(4199, 1030));
        pedPoints.append(QPointF(4140, 1102));
        pedPoints.append(QPointF(4136, 1122));

        // Administration -> Shaw Conference
        if (startLoc == 13 && endLoc == 12) {
            std::reverse(pedPoints.begin(), pedPoints.end());
        }
    }

    // 13
    // Administration <-> TA
    if ((startLoc == 13 && endLoc == 15) || (startLoc == 15 && endLoc == 13)) {
        pedPoints.append(QPointF(4032, 1330));
    }

    // Administration <-> TB
    if ((startLoc == 13 && endLoc == 16) || (startLoc == 16 && endLoc == 13)) {

        // Administration -> TB
        pedPoints.append(QPointF(4032, 1330));
        pedPoints.append(QPointF(3992, 1374));
        pedPoints.append(QPointF(4011, 1392));

        // TB -> Administration
        if (startLoc == 16 && endLoc == 13) {
            std::reverse(pedPoints.begin(), pedPoints.end());
        }
    }

    // Administration <-> lib
    if ((startLoc == 13 && endLoc == 19) || (startLoc == 19 && endLoc == 13)) {

        // Administration -> Lib
        pedPoints.append(QPointF(4032, 1330));
        pedPoints.append(QPointF(3992, 1374));
        pedPoints.append(QPointF(3975, 1374));


        // Lib -> Administration
        if (startLoc == 19 && endLoc == 13) {
            std::reverse(pedPoints.begin(), pedPoints.end());
        }
    }

    // Administration <-> South Gate
    if ((startLoc == 13 && endLoc == 32) || (startLoc == 32 && endLoc == 13)) {

        // Administration -> South Gate
        pedPoints.append(QPointF(4032, 1330));
        pedPoints.append(QPointF(4246, 1516));

        // South Gate -> Administration
        if (startLoc == 32 && endLoc == 13) {
            std::reverse(pedPoints.begin(), pedPoints.end());
        }
    }

    // 14
    // TX <-> TA: Straight Line

    // 15
    // TA <-> TB
    if ((startLoc == 15 && endLoc == 16) || (startLoc == 16 && endLoc == 15)) {

        // TA -> TB
        pedPoints.append(QPointF(3993, 1373));
        pedPoints.append(QPointF(4011, 1392));

        // TB -> TA
        if (startLoc == 16 && endLoc == 15) {
            std::reverse(pedPoints.begin(), pedPoints.end());
        }
    }

    // TA <-> Lib
    if ((startLoc == 15 && endLoc == 19) || (startLoc == 19 && endLoc == 15)) {

        // TA -> Lib
        pedPoints.append(QPointF(4032, 1330));
        pedPoints.append(QPointF(3992, 1374));
        pedPoints.append(QPointF(3975, 1375));
        pedPoints.append(QPointF(3906, 1450));

        // Lib -> TA
        if (startLoc == 19 && endLoc == 15) {
            std::reverse(pedPoints.begin(), pedPoints.end());
        }
    }

    // TA <-> South Gate
    if ((startLoc == 15 && endLoc == 32) || (startLoc == 32 && endLoc == 15)) {

        // TA -> South Gate
        pedPoints.append(QPointF(4032, 1330));
        pedPoints.append(QPointF(4246, 1516));

        // South Gate -> TA
        if (startLoc == 32 && endLoc == 15) {
            std::reverse(pedPoints.begin(), pedPoints.end());
        }
    }

    // 16
    // TB <-> TC: Straight Line

    // TB <-> Lib
    if ((startLoc == 16 && endLoc == 19) || (startLoc == 19 && endLoc == 16)) {
        pedPoints.append(QPointF(3906, 1450));
    }

    // TB <-> South Gate
    if ((startLoc == 16 && endLoc == 32) || (startLoc == 32 && endLoc == 16)) {

        // TB -> South Gate
        pedPoints.append(QPointF(4011, 1392));
        pedPoints.append(QPointF(4206, 1561));
        pedPoints.append(QPointF(4227, 1570));
        pedPoints.append(QPointF(4233, 1569));
        pedPoints.append(QPointF(4273, 1535));

        // South Gate -> TB
        if (startLoc == 32 && endLoc == 16) {
            std::reverse(pedPoints.begin(), pedPoints.end());
        }
    }

    // 17
    // TC <-> TD: Straight Liine

    // 18
    // TD <-> Students Center
    if ((startLoc == 18 && endLoc == 20) || (startLoc == 20 && endLoc == 18)) {

        // TD -> Students Center
        pedPoints.append(QPointF(3619, 1858));
        pedPoints.append(QPointF(3565, 1798));

        // Students Center -> TD
        if (startLoc == 20 && endLoc == 18) {
            std::reverse(pedPoints.begin(), pedPoints.end());
        }
    }

    // TD <-> Lee Building
    if ((startLoc == 18 && endLoc == 21) || (startLoc == 21 && endLoc == 18)) {
        pedPoints.append(QPointF(3619, 1858));
    }

    // 19
    // Lib <-> Students Center
    if ((startLoc == 19 && endLoc == 20) || (startLoc == 20 && endLoc == 19)) {
        pedPoints.append(QPointF(3565, 1797));
    }

    // Lib <-> Lee Building
    if ((startLoc == 19 && endLoc == 21) || (startLoc == 21 && endLoc == 19)) {

        // Lib -> Lee Building
        pedPoints.append(QPointF(3565, 1798));
        pedPoints.append(QPointF(3619, 1858));

        // Lee Building -> Lib
        if (startLoc == 21 && endLoc == 19) {
            std::reverse(pedPoints.begin(), pedPoints.end());
        }
    }

    // 20
    // Students Center <-> Lee Building
    if ((startLoc == 20 && endLoc == 21) || (startLoc == 21 && endLoc == 20)) {

        // Students Center -> Lee Building
        pedPoints.append(QPointF(3565, 1798));
        pedPoints.append(QPointF(3619, 1858));

        // Lee Building -> Students Center
        if (startLoc == 21 && endLoc == 20) {
            std::reverse(pedPoints.begin(), pedPoints.end());
        }
    }

    // Students Center <-> Shaw East
    if ((startLoc == 20 && endLoc == 31) || (startLoc == 31 && endLoc == 20)) {

        // Students Center -> Shaw East
        pedPoints.append(QPointF(3565, 1799));
        pedPoints.append(QPointF(3391, 1982));
        pedPoints.append(QPointF(3243, 2128));
        pedPoints.append(QPointF(3229, 2101));

        // Shaw East -> Students Center
        if (startLoc == 31 && endLoc == 20) {
            std::reverse(pedPoints.begin(), pedPoints.end());
        }
    }

    // 21
    // Lee Building <-> Hui Building: Straight Line

    // 22
    // Hui Building <-> Lib O
    if ((startLoc == 22 && endLoc == 24) || (startLoc == 24 && endLoc == 22)) {

        // Hui Building -> Lib O
        pedPoints.append(QPointF(3461, 2030));
        pedPoints.append(QPointF(3408, 2113));
        pedPoints.append(QPointF(3379, 2176));
        pedPoints.append(QPointF(3358, 2197));
        pedPoints.append(QPointF(3336, 2200));
        pedPoints.append(QPointF(3325, 2214));
        pedPoints.append(QPointF(3330, 2219));
        pedPoints.append(QPointF(3327, 2225));
        pedPoints.append(QPointF(3317, 2219));
        pedPoints.append(QPointF(3312, 2218));
        pedPoints.append(QPointF(3304, 2230));
        pedPoints.append(QPointF(3286, 2218));

        // Lib O -> Hui Building
        if (startLoc == 24 && endLoc == 22) {
            std::reverse(pedPoints.begin(), pedPoints.end());
        }
    }

    // set3
    // 23
    // DY <-> South Gate O
    if ((startLoc == 23 && endLoc == 26) || (startLoc == 26 && endLoc == 23)) {
        pedPoints.append(QPointF(3267, 2587));
    }

    // DY <-> Clock
    if ((startLoc == 23 && endLoc == 33) || (startLoc == 33 && endLoc == 23)) {

        // DY -> Clock
        pedPoints.append(QPointF(3267, 2587));
        pedPoints.append(QPointF(3199, 2517));

        // Clock -> DY
        if (startLoc == 33 && endLoc == 23) {
            std::reverse(pedPoints.begin(), pedPoints.end());
        }
    }

    // 24
    // Lib O <-> ZX: Straight Line

    // Lib O <-> CD
    if ((startLoc == 24 && endLoc == 29) || (startLoc == 29 && endLoc == 24)) {

        // Lib O -> CD
        pedPoints.append(QPointF(3285, 2218));
        pedPoints.append(QPointF(3251, 2173));
        pedPoints.append(QPointF(3243, 2127));

        // CD -> Lib O
        if (startLoc == 29 && endLoc == 24) {
            std::reverse(pedPoints.begin(), pedPoints.end());
        }
    }

    // Lib O <-> Shaw East
    if ((startLoc == 24 && endLoc == 31) || (startLoc == 31 && endLoc == 24)) {

        // Lib O -> Shaw East
        pedPoints.append(QPointF(3285, 2218));
        pedPoints.append(QPointF(3251, 2173));
        pedPoints.append(QPointF(3243, 2127));
        pedPoints.append(QPointF(3230, 2101));

        // Shaw East -> Lib O
        if (startLoc == 31 && endLoc == 24) {
            std::reverse(pedPoints.begin(), pedPoints.end());
        }
    }

    // 25
    // ZX <-> Clock: Straight Line

    // 26
    // South Gate O <-> Clock
    if ((startLoc == 26 && endLoc == 33) || (startLoc == 33 && endLoc == 26)) {

        // South Gate O -> Clock
        pedPoints.append(QPointF(3267, 2587));
        pedPoints.append(QPointF(3199, 2517));

        // Clock -> South Gate O
        if (startLoc == 33 && endLoc == 26) {
            std::reverse(pedPoints.begin(), pedPoints.end());
        }
    }

    // 27
    // ZR <-> LT
    if ((startLoc == 27 && endLoc == 28) || (startLoc == 28 && endLoc == 27)) {
        pedPoints.append(QPointF(3028, 2088));
    }

    // ZR <-> CD
    if ((startLoc == 27 && endLoc == 29) || (startLoc == 29 && endLoc == 27)) {

        // ZR -> CD
        pedPoints.append(QPointF(3141, 2204));
        pedPoints.append(QPointF(3155, 2208));

        // CD -> ZR
        if (startLoc == 29 && endLoc == 27) {
            std::reverse(pedPoints.begin(), pedPoints.end());
        }
    }

    // 28
    // LT <-> Shaw East
    if ((startLoc == 28 && endLoc == 31) || (startLoc == 31 && endLoc == 28)) {

        // LT -> Shaw East
        pedPoints.append(QPointF(3076, 2040));
        pedPoints.append(QPointF(3093, 2032));
        pedPoints.append(QPointF(3136, 2056));
        pedPoints.append(QPointF(3198, 2111));
        pedPoints.append(QPointF(3221, 2094));

        // Shaw East -> LT
        if (startLoc == 31 && endLoc == 28) {
            std::reverse(pedPoints.begin(), pedPoints.end());
        }
    }

    // LT <-> Clock
    if ((startLoc == 28 && endLoc == 33) || (startLoc == 33 && endLoc == 28)) {

        // LT -> Clock
        pedPoints.append(QPointF(2947, 2177));
        pedPoints.append(QPointF(2945, 2199));
        pedPoints.append(QPointF(3033, 2162));
        pedPoints.append(QPointF(3078, 2400));

        // Clock -> LT
        if (startLoc == 33 && endLoc == 28) {
            std::reverse(pedPoints.begin(), pedPoints.end());
        }
    }

    // 29
    // CD <-> Shaw East
    if ((startLoc == 29 && endLoc == 31) || (startLoc == 31 && endLoc == 29)) {

        // CD -> Shaw East
        pedPoints.append(QPointF(3243, 2127));
        pedPoints.append(QPointF(3230, 2101));

        // Shaw East -> CD
        if (startLoc == 31 && endLoc == 29) {
            std::reverse(pedPoints.begin(), pedPoints.end());
        }
    }

    // 30
    // Shaw West <-> Shaw East
    if ((startLoc == 30 && endLoc == 31) || (startLoc == 31 && endLoc == 30)) {
        pedPoints.append(QPointF(3113, 1989));
    }

    // 33
    // Clock <-> Sports Hall: Straight Line

    // 34
    // ResearchX <-> Sports Hall C: Straight Line
    // ResearchX <-> Track Field: Straight Line

    // 35
    // Sports Hall C <-> Sports Hall: Straight Line

    // 37
    // West Gate <-> Track Field
    if ((startLoc == 37 && endLoc == 38) || (startLoc == 38 && endLoc == 37)) {

        // West Gate -> Track Field
        pedPoints.append(QPointF(2427, 2845));
        pedPoints.append(QPointF(2426, 2808));
        pedPoints.append(QPointF(2449, 2729));
        pedPoints.append(QPointF(2532, 2693));
        pedPoints.append(QPointF(2571, 2692));

        // Track Field -> West Gate
        if (startLoc == 38 && endLoc == 37) {
            std::reverse(pedPoints.begin(), pedPoints.end());
        }
    }


    return pedPoints;
}

QVector<QPointF> Widget::drawToBusRoute(int startPt, int endPt) {
    toBusPoints.clear();
    // Route to bus stop
    // Staff Residence <-> Staff Residence Station
    if ((startPt == 7 && endPt == 40) || (startPt == 40 && endPt == 7)) {
        toBusPoints.append(QPointF(578, 1144));
    }

    // Service Center <-> Staff Residence Station
    if ((startPt == 4 && endPt == 40) || (startPt == 40 && endPt == 4)) {

        // Service Center -> Staff Residence Station
        toBusPoints.append(QPointF(958, 1068));
        toBusPoints.append(QPointF(882, 1132));
        toBusPoints.append(QPointF(698, 1226));
        toBusPoints.append(QPointF(638, 1248));
        toBusPoints.append(QPointF(605, 1256));
        toBusPoints.append(QPointF(599, 1246));
        toBusPoints.append(QPointF(589, 1243));
        toBusPoints.append(QPointF(579, 1246));
        toBusPoints.append(QPointF(573, 1220));

        // Staff Residence Station -> Service Center
        if (startPt == 40 && endPt == 4) {
            std::reverse(toBusPoints.begin(), toBusPoints.end());
        }
    }

    // North Gate <-> Staff Residence Station
    if ((startPt == 5 && endPt == 40) || (startPt == 40 && endPt == 5)) {

        // North Gate -> Staff Residence Station
        toBusPoints.append(QPointF(1036, 995));
        toBusPoints.append(QPointF(958, 1068));
        toBusPoints.append(QPointF(882, 1132));
        toBusPoints.append(QPointF(698, 1226));
        toBusPoints.append(QPointF(638, 1248));
        toBusPoints.append(QPointF(605, 1256));
        toBusPoints.append(QPointF(599, 1246));
        toBusPoints.append(QPointF(589, 1243));
        toBusPoints.append(QPointF(579, 1246));
        toBusPoints.append(QPointF(573, 1220));

        // Staff Residence Station -> North Gate
        if (startPt == 40 && endPt == 5) {
            std::reverse(toBusPoints.begin(), toBusPoints.end());
        }
    }

    // Muse <-> College Station
    if ((startPt == 3 && endPt == 39) || (startPt == 39 && endPt == 3)) {

        // Muse -> College Station
        toBusPoints.append(QPointF(1198, 1426));
        toBusPoints.append(QPointF(1207, 1426));
        toBusPoints.append(QPointF(1212, 1431));
        toBusPoints.append(QPointF(1210, 1446));

        // College Station -> Muse
        if (startPt == 39 && endPt == 3) {
            std::reverse(toBusPoints.begin(), toBusPoints.end());
        }
    }

    // Diligentia <-> College Station
    if ((startPt == 2 && endPt == 39) || (startPt == 39 && endPt == 2)) {

        // Diligentia -> College Station
        toBusPoints.append(QPointF(1124, 1286));
        toBusPoints.append(QPointF(1150, 1344));
        toBusPoints.append(QPointF(1198, 1426));
        toBusPoints.append(QPointF(1207, 1426));
        toBusPoints.append(QPointF(1212, 1431));
        toBusPoints.append(QPointF(1210, 1446));

        // College Station -> Diligentia
        if (startPt == 39 && endPt == 2) {
            std::reverse(toBusPoints.begin(), toBusPoints.end());
        }
    }

    // Harmonia <-> College Station
    if ((startPt == 0 && endPt == 39) || (startPt == 39 && endPt == 0)) {
        toBusPoints.append(QPointF(1259, 1496));
    }

    // // DY <-> DY Station
    // if ((startPt == 23 && endPt == 42) || (startPt == 42 && endPt == 23)) {

    //     // DY -> DY Station
    //     toBusPoints.append(QPointF(3285, 2505));
    //     toBusPoints.append(QPointF(3285, 2490));
    //     toBusPoints.append(QPointF(3297, 2470));
    //     toBusPoints.append(QPointF(3430, 2330));
    //     toBusPoints.append(QPointF(3409, 2313));

    //     // DY Station -> DY
    //     if (startPt == 42 && endPt == 23) {
    //         std::reverse(toBusPoints.begin(), toBusPoints.end());
    //     }
    // }

    // Old Lib <-> DY Station
    if ((startPt == 24 && endPt == 42) || (startPt == 42 && endPt == 24)) {

        // Old Lib -> DY Station
        toBusPoints.append(QPointF(3285, 2218));
        toBusPoints.append(QPointF(3409, 2313));

        // DY Station -> Old Lib
        if (startPt == 42 && endPt == 24) {
            std::reverse(toBusPoints.begin(), toBusPoints.end());
        }
    }

    // TD <-> TD Station
    if ((startPt == 18 && endPt == 43) || (startPt == 43 && endPt == 18)) {

        // TD -> TD Station
        toBusPoints.append(QPointF(3667, 1800));
        toBusPoints.append(QPointF(3761, 1865));
        toBusPoints.append(QPointF(3914, 1900));

        // TD Station -> TD
        if (startPt == 43 && endPt == 18) {
            std::reverse(toBusPoints.begin(), toBusPoints.end());
        }
    }

    // TX <-> TX Station
    if ((startPt == 14 && endPt == 44) || (startPt == 44 && endPt == 14)) {
        toBusPoints.append(QPointF(4362, 978));
    }

    // LW Hall <-> ConferenceX Station
    if ((startPt == 11 && endPt == 45) || (startPt == 45 && endPt == 11)) {
        toBusPoints.append(QPointF(4199, 1030));
    }

    // LW Hall <-> TX Station
    if ((startPt == 11 && endPt == 44) || (startPt == 44 && endPt == 11)) {
        toBusPoints.append(QPointF(4362, 978));
    }

    // Administrative <-> Lib Station
    if ((startPt == 13 && endPt == 48) || (startPt == 48 && endPt == 13)) {

        // Administrative -> Lib Station
        toBusPoints.append(QPointF(3898, 1392));
        toBusPoints.append(QPointF(3876, 1404));
        toBusPoints.append(QPointF(3858, 1408));
        toBusPoints.append(QPointF(3839, 1399));
        toBusPoints.append(QPointF(3712, 1293));
        toBusPoints.append(QPointF(3690, 1293));

        // Lib Station -> Administrative
        if (startPt == 48 && endPt == 13) {
            std::reverse(toBusPoints.begin(), toBusPoints.end());
        }
    }

    // Administrative <-> ConferenceX Station
    if ((startPt == 13 && endPt == 45) || (startPt == 45 && endPt == 13)) {

        // Administrative -> ConferenceX Station
        toBusPoints.append(QPointF(4136, 1122));
        toBusPoints.append(QPointF(4140, 1102));
        toBusPoints.append(QPointF(4199, 1030));

        // CnferenceX Station -> Administrative
        if (startPt == 45 && endPt == 13) {
            std::reverse(toBusPoints.begin(), toBusPoints.end());
        }
    }

    // Students Center <-> Students Center Station
    if ((startPt == 20 && endPt == 46) || (startPt == 46 && endPt == 20)) {

        // Students Center -> Students Center Station
        toBusPoints.append(QPointF(3496, 1731));
        toBusPoints.append(QPointF(3490, 1694));
        toBusPoints.append(QPointF(3482, 1683));
        toBusPoints.append(QPointF(3388, 1617));

        // Students Center Station -> Students Center
        if (startPt == 46 && endPt == 20) {
            std::reverse(toBusPoints.begin(), toBusPoints.end());
        }
    }

    // Shaw West <-> Shaw Station
    if ((startPt == 30 && endPt == 47) || (startPt == 47 && endPt == 30)) {

        // Shaw West -> Shaw Station
        toBusPoints.append(QPointF(3114, 1989));
        toBusPoints.append(QPointF(3137, 1960));
        toBusPoints.append(QPointF(3179, 1924));

        // Shaw Station -> Shaw West
        if (startPt == 47 && endPt == 30) {
            std::reverse(toBusPoints.begin(), toBusPoints.end());
        }
    }

    // Shaw East <-> Shaw Station
    if ((startPt == 31 && endPt == 47) || (startPt == 47 && endPt == 31)) {

        // Shaw East -> Shaw Station
        toBusPoints.append(QPointF(3114, 1989));
        toBusPoints.append(QPointF(3137, 1960));
        toBusPoints.append(QPointF(3179, 1924));

        // Shaw Station -> Shaw East
        if (startPt == 47 && endPt == 31) {
            std::reverse(toBusPoints.begin(), toBusPoints.end());
        }
    }

    // Lib <-> Lib Station
    if ((startPt == 19 && endPt == 48) || (startPt == 48 && endPt == 19)) {

        // Lib -> Lib Station
        toBusPoints.append(QPointF(3907, 1450));
        toBusPoints.append(QPointF(3858, 1408));
        toBusPoints.append(QPointF(3712, 1293));
        toBusPoints.append(QPointF(3690, 1293));

        // Lib Station -> Lib
        if (startPt == 48 && endPt == 19) {
            std::reverse(toBusPoints.begin(), toBusPoints.end());
        }
    }

    return toBusPoints;
}

QVector<QPointF> Widget::drawBusRoute(int startBusStop, int endBusStop) {
    busPathPoints.clear();
    // Bus route
    // Staff Residence <-> College
    if ((startBusStop == 39 && endBusStop == 40) || (endBusStop == 39 && startBusStop == 40)) {

        // Staff Residence -> College
        busPathPoints.append(QPointF(573, 1220));
        busPathPoints.append(QPointF(579, 1246));
        busPathPoints.append(QPointF(589, 1243));
        busPathPoints.append(QPointF(599, 1246));
        busPathPoints.append(QPointF(605, 1256));
        busPathPoints.append(QPointF(638, 1248));
        busPathPoints.append(QPointF(698, 1226));
        busPathPoints.append(QPointF(882, 1132));
        busPathPoints.append(QPointF(958, 1068));
        busPathPoints.append(QPointF(1025, 1145));
        busPathPoints.append(QPointF(1096, 1230));
        busPathPoints.append(QPointF(1198, 1426));
        busPathPoints.append(QPointF(1207, 1426));
        busPathPoints.append(QPointF(1212, 1431));
        busPathPoints.append(QPointF(1210, 1446));

        // College -> Staff Residence
        if (startBusStop == 39 && endBusStop == 40) {
            std::reverse(busPathPoints.begin(), busPathPoints.end());
        }
    }

    // College <-> Sports Hall
    if ((startBusStop == 39 && endBusStop == 41) || (endBusStop == 39 && startBusStop == 41)) {

        // College -> Sports Hall
        busPathPoints.append(QPointF(1260, 1500));
        busPathPoints.append(QPointF(1302, 1550));
        busPathPoints.append(QPointF(1300, 1562));
        busPathPoints.append(QPointF(1308, 1567));
        busPathPoints.append(QPointF(1314, 1610));
        busPathPoints.append(QPointF(1276, 1638));
        busPathPoints.append(QPointF(1234, 1686));
        busPathPoints.append(QPointF(1208, 1700));
        busPathPoints.append(QPointF(1099, 1794));
        busPathPoints.append(QPointF(1069, 1844));
        busPathPoints.append(QPointF(1055, 1874));
        busPathPoints.append(QPointF(1059, 1936));
        busPathPoints.append(QPointF(1048, 1948));
        busPathPoints.append(QPointF(1045, 1958));
        busPathPoints.append(QPointF(1048, 1973));
        busPathPoints.append(QPointF(1059, 1986));
        busPathPoints.append(QPointF(1051, 2026));
        busPathPoints.append(QPointF(1053, 2056));
        busPathPoints.append(QPointF(1171, 2472));
        busPathPoints.append(QPointF(1198, 2540));
        busPathPoints.append(QPointF(1223, 2575));
        busPathPoints.append(QPointF(1258, 2606));
        busPathPoints.append(QPointF(1281, 2621));
        busPathPoints.append(QPointF(1373, 2636));
        busPathPoints.append(QPointF(1440, 2631));
        busPathPoints.append(QPointF(1505, 2606));
        busPathPoints.append(QPointF(1603, 2532));
        busPathPoints.append(QPointF(1624, 2528));
        busPathPoints.append(QPointF(1676, 2537));
        busPathPoints.append(QPointF(1716, 2557));
        busPathPoints.append(QPointF(1736, 2567));
        busPathPoints.append(QPointF(1892, 2693));
        busPathPoints.append(QPointF(1921, 2698));
        busPathPoints.append(QPointF(2163, 2694));
        busPathPoints.append(QPointF(2295, 2643));
        busPathPoints.append(QPointF(2317, 2628));
        busPathPoints.append(QPointF(2344, 2627));
        busPathPoints.append(QPointF(2462, 2675));
        busPathPoints.append(QPointF(2532, 2692));
        busPathPoints.append(QPointF(2571, 2692));
        busPathPoints.append(QPointF(2607, 2683));

        // Sports Hall -> College
        if (startBusStop == 41 && endBusStop == 39) {
            std::reverse(busPathPoints.begin(), busPathPoints.end());
        }
    }

    // Sports Hall <-> DY
    if ((startBusStop == 41 && endBusStop == 42) || (endBusStop == 41 && startBusStop == 42)) {

        // Sports Hall -> DY
        busPathPoints.append(QPointF(3096, 2418));
        busPathPoints.append(QPointF(3167, 2330));
        busPathPoints.append(QPointF(3285, 2218));
        busPathPoints.append(QPointF(3409, 2313));

        // DY -> Sports Hall
        if (startBusStop == 42 && endBusStop == 41) {
            std::reverse(busPathPoints.begin(), busPathPoints.end());
        }
    }

    // DY <-> TD
    if ((startBusStop == 42 && endBusStop == 43) || (endBusStop == 42 && startBusStop == 43)) {

        // DY -> TD
        busPathPoints.append(QPointF(3561, 2141));
        busPathPoints.append(QPointF(3575, 2135));
        busPathPoints.append(QPointF(3596, 2142));
        busPathPoints.append(QPointF(3628, 2169));
        busPathPoints.append(QPointF(3648, 2171));
        busPathPoints.append(QPointF(3675, 2158));

        // TD -> DY
        if (startBusStop == 43 && endBusStop == 42) {
            std::reverse(busPathPoints.begin(), busPathPoints.end());
        }
    }

    // TD <-> TX
    if ((startBusStop == 43 && endBusStop == 44) || (endBusStop == 43 && startBusStop == 44)) {

        // TD -> TX
        busPathPoints.append(QPointF(4207, 1560));
        busPathPoints.append(QPointF(4247, 1516));
        busPathPoints.append(QPointF(4551, 1190));
        busPathPoints.append(QPointF(4555, 1167));
        busPathPoints.append(QPointF(4551, 1149));
        busPathPoints.append(QPointF(4537, 1132));

        // TX -> TD
        if (startBusStop == 44 && endBusStop == 43) {
            std::reverse(busPathPoints.begin(), busPathPoints.end());
        }
    }

    // TX <-> ConferenceX
    if ((startBusStop == 44 && endBusStop == 45) || (endBusStop == 44 && startBusStop == 45)) {

        // TX -> ConferenceX
        busPathPoints.append(QPointF(4362, 978));
        busPathPoints.append(QPointF(4306, 923));
        busPathPoints.append(QPointF(4199, 1030));

        // ConferenceX -> TX
        if (startBusStop == 45 && endBusStop == 44) {
            std::reverse(busPathPoints.begin(), busPathPoints.end());
        }
    }

    // Sports Hall -> Students Center
    if ((startBusStop == 41 && endBusStop == 46)) {

        busPathPoints.append(QPointF(3096, 2418));
        busPathPoints.append(QPointF(3167, 2330));
        busPathPoints.append(QPointF(3285, 2218));
        busPathPoints.append(QPointF(3251, 2173));
        busPathPoints.append(QPointF(3243, 2127));
        busPathPoints.append(QPointF(3230, 2101));
        busPathPoints.append(QPointF(3114, 1989));
        busPathPoints.append(QPointF(3137, 1960));
        busPathPoints.append(QPointF(3179, 1924));
        busPathPoints.append(QPointF(3228, 1848));
        busPathPoints.append(QPointF(3246, 1810));
        busPathPoints.append(QPointF(3243, 1804));
        busPathPoints.append(QPointF(3248, 1788));
        busPathPoints.append(QPointF(3269, 1753));
        busPathPoints.append(QPointF(3325, 1684));
    }

    // Students Center -> Lib
    if ((startBusStop == 46 && endBusStop == 48)) {

        busPathPoints.append(QPointF(3580, 1408));
    }

    // Lib -> Shaw
    if ((startBusStop == 48 && endBusStop == 47)) {

        busPathPoints.append(QPointF(3580, 1408));
        busPathPoints.append(QPointF(3325, 1684));
        busPathPoints.append(QPointF(3269, 1753));
        busPathPoints.append(QPointF(3248, 1788));
        busPathPoints.append(QPointF(3243, 1804));
        busPathPoints.append(QPointF(3246, 1810));
        busPathPoints.append(QPointF(3228, 1848));
    }

    // Shaw -> Sports Hall
    if ((startBusStop == 47 && endBusStop == 41)) {

        busPathPoints.append(QPointF(3179, 1924));
        busPathPoints.append(QPointF(3137, 1960));
        busPathPoints.append(QPointF(3114, 1989));
        busPathPoints.append(QPointF(3230, 2101));
        busPathPoints.append(QPointF(3243, 2127));
        busPathPoints.append(QPointF(3251, 2173));
        busPathPoints.append(QPointF(3285, 2218));
        busPathPoints.append(QPointF(3167, 2330));
        busPathPoints.append(QPointF(3096, 2418));
    }

    return busPathPoints;
}

// Move the map by dragging
void Widget::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        lastMousePos = event->pos();
        dragging = true;
    }
}

void Widget::mouseMoveEvent(QMouseEvent *event) {
    if (dragging) {
        QPoint delta = event->pos() - lastMousePos;
        view->horizontalScrollBar()->setValue(view->horizontalScrollBar()->value()-delta.x());
        view->verticalScrollBar()->setValue(view->verticalScrollBar()->value()-delta.y());
        lastMousePos = event->pos();
    }
}

void Widget::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        dragging = false;
    }
}

// Adjust map size
// By mouse
void Widget::mouseControl(QWheelEvent *event) {
    if (event->angleDelta().y()>0) {
        view->scale(1.1, 1.1);
    } else {
        view->scale(1.0/1.1, 1.0/1.1);
    }
}

// By keyboard
void Widget::keyPressEvent(QKeyEvent *event) {

    if (event->key() == Qt::Key_Plus && scale < maxScale) {
        view->scale(1.1, 1.1);
        scale *= 1.1;
    } else if (event->key() == Qt::Key_Minus && scale > minScale) {
        view->scale(1.0/1.1, 1.0/1.1);
        scale *= 0.9;
    }

    if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) {
        searchLocation();
    }
}

// Modify input
void Widget::modifyStart(const QString &newStart) {
    // searchedStart = false;
    searchLocation();
    start = newStart;
}

void Widget::modifyEnd(const QString &newEnd) {
    searchLocation();
    // searchedEnd = false;
    end = newEnd;
}

// Search location
void Widget::searchLocation() {
    start = startComboBox->lineEdit()->text();

    vector<pair<int, string>> possibleStart  = fuzzySearch(location, start.toStdString());
    QStringList suggestedStart;

    for (auto &s : possibleStart) {
        suggestedStart << QString::fromStdString(s.second);
    }

    qDebug() << searchedStart;
    if (suggestedStart.size() > 0 && searchedStart == false) {
        searchedStart = true;
        startComboBox->clear();
        startComboBox->addItems(suggestedStart);
        startComboBox->showPopup();
    }

    end = endComboBox->lineEdit()->text();

    vector<pair<int, string>> possibleEnd = fuzzySearch(location, end.toStdString());
    QStringList suggestedEnd;
    for (auto &e : possibleEnd) {
        suggestedEnd << QString::fromStdString(e.second);
    }

    if (suggestedEnd.size() > 0 && searchedEnd == false) {
        searchedEnd = true;
        endComboBox->clear();
        endComboBox->addItems(suggestedEnd);
        endComboBox->showPopup();
    }

    submitButton->setEnabled(true);
}
// Convert text to number
int Widget::inputStartText() {
    // Input starting point
    // startLineEdit->setFocus();
    // QString start = startLineEdit->text();
    // QString start = startComboBox->lineEdit()->text();

    // vector<pair<int, string>> possibleStart  = fuzzySearch(location, start.toStdString());
    // QStringList suggestedStart;

    // for (auto &s : possibleStart) {
    //     suggestedStart << QString::fromStdString(s.second);
    // }

    // qDebug() << "S" << suggestedStart;

    // startCompleter->setModel(new QStringListModel(suggestedStart, startCompleter));
    // startCompleter->complete();
    // startComboBox->clear();
    // startCombobox->addItems(suggestedStart);

    // for (int i = 0; i < startComboBox->count(); i++) {
    //     if (startComboBox->itemText(i) != suggestedStart[0] &&
    //         startComboBox->itemText(i) != suggestedStart[1] &&
    //         startComboBox->itemText(i) != suggestedStart[2]) {
    //         startComboBox->removeItem(i);
    //     }
    // }

    // if (startComboBox->count() != 0) {
    //     startComboBox->showPopup();
    // }

    for (const auto &item : location) {
        if (item.second == start) {
            return item.first;
            }
    }
    return -1;
}

int Widget::inputEndText() {
    // Input destination

    // endLineEdit->setFocus();
    // QString end = endLineEdit->text();
    // QString end = endComboBox->lineEdit()->text();

    // vector<pair<int, string>> possibleEnd = fuzzySearch(location, end.toStdString());
    // QStringList suggestedEnd;

    // for (auto &e : possibleEnd) {
    //     suggestedEnd << QString::fromStdString(e.second);
    // }

    // qDebug() << "E" << suggestedEnd;

    // endCompleter->setModel(new QStringListModel(suggestedEnd, endCompleter));
    // endCompleter->complete();

    // for (int i = 0; i < endComboBox->count(); i++) {
    //     if (endComboBox->itemText(i) != suggestedEnd[0] &&
    //         endComboBox->itemText(i) != suggestedEnd[1] &&
    //         endComboBox->itemText(i) != suggestedEnd[2]) {
    //         endComboBox->removeItem(i);
    //     }
    // }

    // endComboBox->showPopup();

    for (const auto &item : location) {
        if (item.second == end) {
            return item.first;
        }
    }
    return -1;
}

void Widget::onSubmit() {
    qDebug() << start;
    qDebug() << end;
    int s = inputStartText();
    int e = inputEndText();

    // Clear the path & arrow
    for (auto item : scene->items()) {
        if (item->type() == QGraphicsLineItem::Type || item->type() == QGraphicsPolygonItem::Type || item->type() == QGraphicsEllipseItem::Type) {
            scene->removeItem(item);
            delete item;
        }
    }

    QString busInfo;
    double totalDistance = 0.0;

    if (s != -1 && e != -1) {
        passedNode = dijkstra(G, s, e, totalDistance);
        drawRoute();
        findPath(G, passedNode, busInfo);
    } else {
        QMessageBox::warning(nullptr, "Warning", "Invalid location!", QMessageBox::Ok);
    }

    resultLabel->setText(busInfo);
    // startLineEdit->clear();
    // endLineEdit->clear();
    preAngle = 0;
    loc = 1;
}

void Widget::startNavigation() {
    searchButton->setEnabled(false);
    startButton->setEnabled(false);

    // Initailize angle
    double angle = atan2((pathPoints[1] - pathPoints[0]).y(), (pathPoints[1] - pathPoints[0]).x()) * 180/M_PI;
    double rotationAngle = atan2(-1, 0) * 180/M_PI - angle;

    if (rotationAngle > 180) {
        rotationAngle -= 360;
    } else if (rotationAngle < -180) {
        rotationAngle += 360;
    }

    // Initialize position & angle
    arrow->setRotation(atan2(-1, 0) * 180/M_PI);

    static double currentAngle = pixmapItem->rotation() + rotationAngle;
    // static double currentAngle = rotationAngle;
    double rotationSpeed = 0.5;

    currentAngle += (rotationAngle-currentAngle) * rotationSpeed;

    pixmapItem->setRotation(currentAngle);
    for (auto item : scene->items()) {
        if (item->type() == QGraphicsLineItem::Type || item->type() == QGraphicsEllipseItem::Type) {
            item->setRotation(currentAngle);
        }
    }

    timer->start(100);
    if (currentPosition < pathPoints.size() - 1) {
        QPointF start = pathPoints[currentPosition];
        QPointF end = pathPoints[currentPosition + 1];

        // Update instructions
        instrucLabel->setText("Next destination: " + QString::fromStdString(G.vexs[passedNode[loc]]));

        // Calculate the next position of arrow
        double step = 1.0; // pace
        QPointF length = end - start;
        QPointF direction = (length) * 1/sqrt(length.x()*length.x() + length.y()*length.y()); // vector (of the direction)
        QPointF newPosition = arrow->pos() + direction * step;

        //Angle
        double angle = atan2(direction.y(), direction.x()) * 180/M_PI;
        double rotationAngle = finalAngle - angle;

        if (rotationAngle > 180) {
            rotationAngle -= 360;
        } else if (rotationAngle < -180) {
            rotationAngle += 360;
        }

        if (abs(preAngle - rotationAngle) > 180) {
            if (rotationAngle < 0) {
                rotationAngle += 360;
            } else {
                rotationAngle -= 360;
            }
        }

        // Update position & angle
        arrow->setPos(newPosition);

        static double currentAngle = pixmapItem->rotation() + rotationAngle;
        double rotationSpeed = 0.5;

        currentAngle += (rotationAngle-currentAngle) * rotationSpeed;

        pixmapItem->setRotation(currentAngle);
        for (auto item : scene->items()) {
            if (item->type() == QGraphicsLineItem::Type || item->type() == QGraphicsEllipseItem::Type) {
                item->setRotation(currentAngle);
            }
        }

        pixmapItem->setTransformOriginPoint(newPosition);
        pixmapItem->setRotation(currentAngle);
        for (auto item : scene->items()) {
            if (item->type() == QGraphicsLineItem::Type || item->type() == QGraphicsEllipseItem::Type) {
                item->setTransformOriginPoint(newPosition);
                item->setRotation(currentAngle);
            }
        }

        view->centerOn(newPosition);

        // Check whether at the end of current path
        if (QLineF(newPosition, end).length() < step) {
            arrow->setPos(end);
            preAngle = rotationAngle;
            currentPosition++;
            postPosition++;
            if (pathPoints[currentPosition] == QPointF (G.xLabel[passedNode[loc]], G.yLabel[passedNode[loc]])) {
                loc++;
            }
        }

    } else {
        // Finalize angle
        double angle = atan2((pathPoints[pathPoints.size()-1] - pathPoints[pathPoints.size()-2]).y(),
                             (pathPoints[pathPoints.size()-1] - pathPoints[pathPoints.size()-2]).x()) * 180/M_PI;

        pixmapItem->setRotation(finalAngle - angle);
        for (auto item : scene->items()) {
            if (item->type() == QGraphicsLineItem::Type || item->type() == QGraphicsEllipseItem::Type) {
                item->setRotation(finalAngle - angle);
            }
        }

        pauseButton->setEnabled(false);
        searchButton->setEnabled(true);
        searchedStart = false;
        searchedEnd = false;
        timer->stop(); // End of navigation
    }
}

void Widget::pauseNavigation() {
    isPaused = !isPaused;
    if (isPaused) {
        pauseButton->setText("Pause");
        timer->start(100);
    } else {
        timer->stop();
        pauseButton->setText("Continue");
    }
}
