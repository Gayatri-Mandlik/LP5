
#include <iostream>
#include <vector>
#include <stack>
#include <omp.h>

using namespace std;

class Graph {
public:
    int nodes;
    vector<vector<int>> adjList;

    Graph(int n) {
        nodes = n;
        adjList.resize(n);
    }

    // Add edge in undirected graph
    void addEdge(int u, int v) {
        adjList[u].push_back(v);
        adjList[v].push_back(u);
    }

    // Parallel DFS
    void parallelDFS(int start) {
        vector<bool> visited(nodes, false);
        stack<int> s;

        s.push(start);

        cout << "\nParallel DFS Traversal: ";

        while (!s.empty()) {

            int current;

#pragma omp critical
            {
                current = s.top();
                s.pop();
            }

            if (!visited[current]) {

                visited[current] = true;
                cout << current << " ";

#pragma omp parallel for
                for (int i = 0; i < adjList[current].size(); i++) {

                    int neighbor = adjList[current][i];

#pragma omp critical
                    {
                        if (!visited[neighbor]) {
                            s.push(neighbor);
                        }
                    }
                }
            }
        }

        cout << endl;
    }
};

int main() {

    int n, e;

    cout << "Enter number of nodes: ";
    cin >> n;

    Graph g(n);

    cout << "Enter number of edges: ";
    cin >> e;

    cout << "\nEnter edges (u v):\n";

    for (int i = 0; i < e; i++) {
        int u, v;
        cin >> u >> v;
        g.addEdge(u, v);
    }

    int start;

    cout << "\nEnter starting node: ";
    cin >> start;

    g.parallelDFS(start);

    return 0;
}