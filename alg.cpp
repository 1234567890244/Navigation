#include <iostream>
#include <vector>
#include <list>
using namespace std;

// define a structure to represent edge
struct Edge {
    int to;       // goal
    int weight;   // weight of edge
    Edge(int t, int w) : to(t), weight(w) {}
};

// define the Graph class
class Graph {
private:
    int V;  // number of nodes in the Graph
    vector<list <Edge> > adjList;  // adjacency list

public:
    Graph(int vertices) : V(vertices), adjList(vertices) {}

    // add edge（with directions）
    void addEdge(int from, int to, int weight) {
        adjList[from].push_back(Edge(to, weight));
    }

    // if undirected
    void addUndirectedEdge(int from, int to, int weight) {
        addEdge(from, to, weight);
        addEdge(to, from, weight);  // add edge of the opposite direction
    }

    // print adjacency list
    void printGraph() const {
        for (int i = 0; i < V; ++i) {
            cout << "Node " << i << ": ";
            for (const auto& edge : adjList[i]) {
                cout << "(to: " << edge.to << ", weight: " << edge.weight << ") ";
            }
            cout << endl;
        }
    }

    // get the neighbor of node
    const list<Edge>& getNeighbors(int node) const {
        return adjList[node];
    }
};

int main1() {
    // create a Graph with number of nodes 5
    Graph graph(5);

    // add edge (from, to, weight)
    graph.addEdge(0, 1, 2);
    graph.addEdge(0, 4, 1);
    graph.addEdge(1, 2, 3);
    graph.addEdge(1, 3, 5);
    graph.addEdge(2, 3, 1);
    graph.addEdge(3, 4, 2);

    // print adjacency list
    cout << "Graph adjacency list:" << endl;
    graph.printGraph();

    return 0;
}
