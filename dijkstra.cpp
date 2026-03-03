#include <iostream>
#include <QApplication>
#include <QWidget>
#include <QInputDialog>
#include <QMessageBox>
#include <limits>
#include "Dijkstra.h"
#include "MGraph.h"
#include <QString>
using namespace std;

// Dijkstra
vector<int> dijkstra(MGraph &G, int start, int end, double &totalDistance) {
    const int num = 49;
    vector<double> dist(num, numeric_limits<double>::infinity()); // vector of the shortest distance
    vector<int> prev(num, -1); // record the prenodes on the path
    vector<bool> visited(num, false); // record whether the node has been visited

    dist[start] = 0;

    // find the shortest path
    for (int i = 0; i < num; ++i) {
        // find the node with the shortest path among the unvisited nodes
        int u = -1;
        double minDist = numeric_limits<double>::infinity();
        for (int j = 0; j < num; ++j) {
            if (!visited[j] && dist[j] < minDist) {
                u = j;
                minDist = dist[j];
            }
        }

        // if cannot find such nodes, break the loop
        if (u == -1) break;

        // mark u as visited
        visited[u] = true;

        // upgraade the distance of neighbors
        for (int v = 0; v < num; ++v) {
            if (!visited[v] && G.arcs[u][v] != INFINITY) {
                double newDist = dist[u] + G.arcs[u][v];
                if (newDist < dist[v]) {
                    dist[v] = newDist;
                    prev[v] = u;
                }
            }
        }
    }

    // construct the shortest path from start to end
    vector<int> path;
    for (int at = end; at != -1; at = prev[at]) {
        path.insert(path.begin(), at);
    }

    // check whether there is a valid path
    if (path.size() == 1 && path[0] == start) {
        path.clear(); // no valid path
    } else {
        totalDistance = dist[end];
    }

    return path;
}

void findPath(MGraph &G, vector<int> &path, QString& busInfo) {
    // output campus bus info
    busInfo = "\n Campus shuttle bus route：\n";

    int busRouteFound = -1;
    int cnt = 0;
    for (size_t i = 0; i < path.size() - 1; ++ i) {
        for (size_t j = i+1; j < path.size(); ++j) {
            if (cnt == 5) {
                busInfo += "\n";
                cnt = 0;
            }
            if (G.campusBus[path[i]][path[j]]) {
                busInfo += QString::fromStdString(G.vexs[path[i]]) + "->";
                busRouteFound = j;
                cnt++;
            }
        }
    }
    if (busRouteFound == -1) {
        busInfo += "None";
    } else {
        busInfo +=  QString::fromStdString(G.vexs[path[busRouteFound]]);
    }
}
