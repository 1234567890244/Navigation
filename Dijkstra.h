#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include <vector>
#include "MGraph.h"
#include <QString>

using namespace std;

vector<int> dijkstra(MGraph &G, int start, int end, double &totalDistance);

void findPath(MGraph &G, vector<int> &path, QString &busInfo);

#endif // DIJKSTRA_H
