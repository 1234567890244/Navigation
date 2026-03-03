#include "buspath.h"
#include "widget.h"
#include "MGraph.h"
#include "collectdata.h"
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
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
#include "Dijkstra.h"
#include <QString>
#include <QTimer>
#include <QPen>

Widget::drawBusRoute(int startBusStop, int endBusStop) {
    // //教职员宿舍7-思廷3-体育馆36
    // G.arcs[39][40] = G.arcs[40][39] = 0.404;
    // G.arcs[39][41] = G.arcs[41][39] = 1.293;
    // //体育馆之后的一号线
    // //体育馆36-道远楼23-TeachingD18-TX14
    // G.arcs[41][42] = G.arcs[42][41] = 0.323;
    // G.arcs[42][43] = G.arcs[43][42] = 0.207;
    // G.arcs[43][44] = G.arcs[44][43] = 0.485;

    // //体育馆之后的二号线
    // //体育馆36-（学生中心20-逸夫书院西座30）-大学图书馆19 部分是单向的
    // G.arcs[41][46] = 0.501;
    // G.arcs[46][48] = 0.191;
    // G.arcs[48][47] = 0.338;
    // G.arcs[47][41] = 0.354;
    // for (int i = 0; i < passedNode.size(); i++) {
    //     qDebug() << passedNode;
    //     double xLabel = G.xLabel[passedNode[i]];
    //     double yLabel = G.yLabel[passedNode[i]];
    //     pathPoints.append(QPointF(xLabel, yLabel));
    // }

    // Draw path
    if ((startBusStop == 39 && endBusStop == 40) || (endBusStop == 39 && startBusStop == 40)) {
        busPathPoints.append(QPointF(1220, 573));
        busPathPoints.append(QPointF(1246, 579));
        busPathPoints.append(QPointF(1243, 589));
        busPathPoints.append(QPointF(1246, 599));
        busPathPoints.append(QPointF(1256, 605));
        busPathPoints.append(QPointF(1248, 638));
        busPathPoints.append(QPointF(1226, 698));
        busPathPoints.append(QPointF(1132, 882));
        busPathPoints.append(QPointF(1068, 958));
        busPathPoints.append(QPointF(1145, 1025));
        busPathPoints.append(QPointF(1230, 1096));
        busPathPoints.append(QPointF(1426, 1198));
        busPathPoints.append(QPointF(1426, 1207));
        busPathPoints.append(QPointF(1431, 1212));
        busPathPoints.append(QPointF(1446, 1210));
        busPathPoints.append(QPointF(1243, 589));
    }

    if ((startBusStop == 39 && endBusStop == 41) || (endBusStop == 39 && startBusStop == 41)) {
        busPathPoints.append(QPointF(1500, 1260));
        busPathPoints.append(QPointF(1550, 1302));
        busPathPoints.append(QPointF(1562, 1300));
        busPathPoints.append(QPointF(1567, 1308));
        busPathPoints.append(QPointF(1610, 1314));
        busPathPoints.append(QPointF(1638, 1276));
        busPathPoints.append(QPointF(1686, 1234));
        busPathPoints.append(QPointF(1700, 1208));
        busPathPoints.append(QPointF(1794, 1099));
        busPathPoints.append(QPointF(1844, 1069));
        busPathPoints.append(QPointF(1874, 1055));
        busPathPoints.append(QPointF(1936, 1059));
        busPathPoints.append(QPointF(1948, 1048));
        busPathPoints.append(QPointF(1958, 1045));
        busPathPoints.append(QPointF(1973, 1048));
        busPathPoints.append(QPointF(1986, 1059));
        busPathPoints.append(QPointF(2026, 1051));
        busPathPoints.append(QPointF(2056, 1053));
        busPathPoints.append(QPointF(2472, 1171));
        busPathPoints.append(QPointF(2540, 1198));
        busPathPoints.append(QPointF(2575, 1223));
        busPathPoints.append(QPointF(2606, 1258));
        busPathPoints.append(QPointF(2621, 1281));
        busPathPoints.append(QPointF(2636, 1373));
        busPathPoints.append(QPointF(2631, 1440));
        busPathPoints.append(QPointF(2606, 1505));
        busPathPoints.append(QPointF(2532, 1603));
        busPathPoints.append(QPointF(2528, 1624));
        busPathPoints.append(QPointF(2537, 1676));
        busPathPoints.append(QPointF(2557, 1716));
        busPathPoints.append(QPointF(2567, 1736));
        busPathPoints.append(QPointF(2693, 1892));
        busPathPoints.append(QPointF(2698, 1921));
        busPathPoints.append(QPointF(2694, 2163));
        busPathPoints.append(QPointF(2643, 2295));
        busPathPoints.append(QPointF(2628, 2317));
        busPathPoints.append(QPointF(2627, 2344));
        busPathPoints.append(QPointF(2675, 2462));
        busPathPoints.append(QPointF(2692, 2532));
        busPathPoints.append(QPointF(2692, 2571));
        busPathPoints.append(QPointF(2683, 2607));
    }

    if ((startBusStop == 41 && endBusStop == 42) || (endBusStop == 41 && startBusStop == 42)) {
        busPathPoints.append(QPointF(2418, 3096));
        busPathPoints.append(QPointF(2330, 3167));
        busPathPoints.append(QPointF(2218, 3285));
        busPathPoints.append(QPointF(2313, 3409));
    }

    if ((startBusStop == 42 && endBusStop == 43) || (endBusStop == 42 && startBusStop == 43)) {
        busPathPoints.append(QPointF(2141, 3561));
        busPathPoints.append(QPointF(2135, 3575));
        busPathPoints.append(QPointF(2142, 3596));
        busPathPoints.append(QPointF(2169, 3628));
        busPathPoints.append(QPointF(2171, 3648));
        busPathPoints.append(QPointF(2158, 3675));
    }

    if ((startBusStop == 43 && endBusStop == 44) || (endBusStop == 43 && startBusStop == 44)) {
        busPathPoints.append(QPointF(1190, 4551));
        busPathPoints.append(QPointF(1167, 4555));
        busPathPoints.append(QPointF(1149, 4551));
        busPathPoints.append(QPointF(1132, 4537));
    }

    if ((startBusStop == 44 && endBusStop == 45) || (endBusStop == 44 && startBusStop == 45)) {
        busPathPoints.append(QPointF(978, 4362));
        busPathPoints.append(QPointF(923, 4306));
        busPathPoints.append(QPointF(1030, 4199));
    }

    if ((startBusStop == 41 && endBusStop == 46)) {
        busPathPoints.append(QPointF(2418, 3096));
        busPathPoints.append(QPointF(2330, 3167));
        busPathPoints.append(QPointF(2218, 3285));
        busPathPoints.append(QPointF(2173, 3251));
        busPathPoints.append(QPointF(2127, 3243));
        busPathPoints.append(QPointF(2101, 3230));
        busPathPoints.append(QPointF(1989, 3114));
        busPathPoints.append(QPointF(1960, 3137));
        busPathPoints.append(QPointF(1924, 3179));
        busPathPoints.append(QPointF(1848, 3228));
        busPathPoints.append(QPointF(1810, 3246));
        busPathPoints.append(QPointF(1804, 3243));
        busPathPoints.append(QPointF(1788, 3248));
        busPathPoints.append(QPointF(1753, 3269));
        busPathPoints.append(QPointF(1684, 3325));
    }

    if ((startBusStop == 46 && endBusStop == 48)) {
        busPathPoints.append(QPointF(1408, 3580));
    }

    if ((startBusStop == 48 && endBusStop == 47)) {
        busPathPoints.append(QPointF(1408, 3580));
        busPathPoints.append(QPointF(1684, 3325));
        busPathPoints.append(QPointF(1753, 3269));
        busPathPoints.append(QPointF(1788, 3248));
        busPathPoints.append(QPointF(1804, 3243));
        busPathPoints.append(QPointF(1810, 3246));
        busPathPoints.append(QPointF(1848, 3228));
    }

    if ((startBusStop == 47 && endBusStop == 41)) {
        busPathPoints.append(QPointF(1924, 3179));
        busPathPoints.append(QPointF(1960, 3137));
        busPathPoints.append(QPointF(1989, 3114));
        busPathPoints.append(QPointF(2101, 3230));
        busPathPoints.append(QPointF(2127, 3243));
        busPathPoints.append(QPointF(2173, 3251));
        busPathPoints.append(QPointF(2218, 3285));
        busPathPoints.append(QPointF(2330, 3167));
        busPathPoints.append(QPointF(2418, 3096));
    }

    return busPathPoints;
}
