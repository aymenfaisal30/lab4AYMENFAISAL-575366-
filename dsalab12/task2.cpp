#include <iostream>
#include <list>
#include <queue>
using namespace std;

class Graph {
    int vertices;
    list<int>* adj;

public:

    Graph(int v) {
        vertices = v;
        adj = new list<int>[vertices];
    }

    void addEdge(int u, int v) {

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void displayGraph() {

        cout << "\nAdjacency List:\n";

        for (int i = 0; i < vertices; i++) {
            cout << i << " -> ";

            for (int node : adj[i]) {
                cout << node << " ";
            }

            cout << endl;
        }
    }

    void BFS(int start) {

        bool* visited = new bool[vertices];

        for (int i = 0; i < vertices; i++)
            visited[i] = false;

        queue<int> q;

        visited[start] = true;
        q.push(start);

        cout << "\nBFS Traversal: ";

        while (!q.empty()) {

            int current = q.front();

            cout << current << " ";

            q.pop();

            for (int node : adj[current]) {

                if (!visited[node]) {
                    visited[node] = true;
                    q.push(node);
                }
            }
        }

        delete[] visited;
    }

    void DFSHelper(int vertex, bool visited[]) {

        visited[vertex] = true;

        cout << vertex << " ";

        for (int node : adj[vertex]) {

            if (!visited[node]) {
                DFSHelper(node, visited);
            }
        }
    }

    void DFS(int start) {

        bool* visited = new bool[vertices];

        for (int i = 0; i < vertices; i++)
            visited[i] = false;

        cout << "\nDFS Traversal: ";

        DFSHelper(start, visited);

        delete[] visited;
    }

    bool cycleHelper(int vertex, bool visited[], int parent) {

        visited[vertex] = true;

        for (int node : adj[vertex]) {

            if (!visited[node]) {

                if (cycleHelper(node, visited, vertex))
                    return true;
            }

            else if (node != parent) {

                return true;
            }
        }

        return false;
    }

    bool hasCycle() {

        bool* visited = new bool[vertices];

        for (int i = 0; i < vertices; i++)
            visited[i] = false;

        for (int i = 0; i < vertices; i++) {

            if (!visited[i]) {

                if (cycleHelper(i, visited, -1)) {

                    delete[] visited;
                    return true;
                }
            }
        }

        delete[] visited;

        return false;
    }

    ~Graph() {
        delete[] adj;
    }
};

int main() {

    int n, e;

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter number of edges: ";
    cin >> e;

    Graph g(n);

    cout << "\nEnter edges (u v):\n";

    for (int i = 0; i < e; i++) {

        int u, v;

        cin >> u >> v;

        if (u < 0 || u >= n || v < 0 || v >= n) {
            cout << "Invalid edge. Try again.\n";
            i--;
            continue;
        }

        g.addEdge(u, v);
    }

    g.displayGraph();

    int start;

    cout << "\nEnter starting vertex: ";
    cin >> start;

    if (start < 0 || start >= n) {
        cout << "Invalid starting vertex.\n";
        return 0;
    }

    g.BFS(start);
    g.DFS(start);

    cout << "\n\nCycle Detection:\n";

    if (g.hasCycle())
        cout << "Cycle Detected in Graph";

    else
        cout << "No Cycle Found in Graph";

    cout << endl;

    return 0;
}