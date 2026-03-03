// MGraph.h

#ifndef MGRAPH_H
#define MGRAPH_H

#include <string>

using namespace std;

struct MGraph {
    int vexnum = 49;        // total number of locations
    int arcnum;        // total number of edges（path）
    string vexs[49]; // name of locations
    double vexx[49];   // longitude
    double vexy[49];   // latitude
    int xLabel[49];
    int yLabel[49];
    double arcs[49][49]; // length between two edges（distance）
    bool campusBus[49][49]; // whether two locations connected by bus
};

void fillGraph(MGraph& G);

#endif // MGRAPH_H
