#ifndef COLLECTDATA_H
#define COLLECTDATA_H

#include "MGraph.h"

using namespace std;

void collectData(MGraph &G);
double distance(double lat1, double lat2, double lon1, double lon2);
void fillGraph(MGraph &G);

#endif // COLLECTDATA_H
