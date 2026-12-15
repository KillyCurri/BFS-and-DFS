#include <iostream>
#include <queue>
#include <vector>
using namespace std;

class Graph {
    int V;                       // number of vertices
    vector<vector<int>> adj;     // adjacency list

    void dfsHelper(int u, vector<bool>& visited) {
        visited[u] = true;
        cout << u << " ";
        for (int v : adj[u])
            if (!visited[v])
                dfsHelper(v, visited);
    }

public:
    explicit Graph(int vertices) : V(vertices), adj(vertices) {}

    void addEdge(int u, int v) {   // undirected edge
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Breadth-First Search: visits vertices level by level using a queue.
    void BFS(int start) {
        vector<bool> visited(V, false);
        queue<int> q;

        visited[start] = true;     // mark when enqueued so a vertex is never queued twice
        q.push(start);

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            cout << u << " ";

            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }
        cout << "\n";
    }

    // Depth-First Search: goes as deep as possible before backtracking (recursion = stack).
    void DFS(int start) {
        vector<bool> visited(V, false);
        dfsHelper(start, visited);
        cout << "\n";
    }
};

int main() {
    Graph g(7);
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(1, 4);
    g.addEdge(2, 5);
    g.addEdge(2, 6);
    g.addEdge(4, 5);

    cout << "BFS from 0: ";
    g.BFS(0);

    cout << "DFS from 0: ";
    g.DFS(0);

    return 0;
}
