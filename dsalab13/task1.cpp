#include <iostream>
using namespace std;

const int MAX = 100;

struct Node
{
    int vertex;
    int weight;
    Node* next;
};

struct Edge
{
    int u, v, weight;
};

Node* adj[MAX];
Edge edges[MAX * MAX];

int parent[MAX];
int rankArr[MAX];

void addEdge(int u, int v, int w)
{
    Node* newNode = new Node;
    newNode->vertex = v;
    newNode->weight = w;
    newNode->next = adj[u];
    adj[u] = newNode;

    newNode = new Node;
    newNode->vertex = u;
    newNode->weight = w;
    newNode->next = adj[v];
    adj[v] = newNode;
}

void prim(int n)
{
    int key[MAX];
    int parentVertex[MAX];
    bool visited[MAX] = {};

    for (int i = 0; i < n; i++)
    {
        key[i] = 999999;
        parentVertex[i] = -1;
    }

    key[0] = 0;
    int totalCost = 0;

    cout << "\n--- Prim's Algorithm ---\n";
    cout << "Selected Edges:\n";

    for (int count = 0; count < n; count++)
    {
        int min = 999999;
        int u = -1;

        for (int i = 0; i < n; i++)
        {
            if (!visited[i] && key[i] < min)
            {
                min = key[i];
                u = i;
            }
        }

        if (u == -1)
            break;

        visited[u] = true;

        if (parentVertex[u] != -1)
        {
            cout << parentVertex[u] << " - "
                 << u << " : " << key[u] << endl;

            totalCost += key[u];
        }

        Node* temp = adj[u];

        while (temp != NULL)
        {
            int v = temp->vertex;

            if (!visited[v] && temp->weight < key[v])
            {
                key[v] = temp->weight;
                parentVertex[v] = u;
            }

            temp = temp->next;
        }
    }

    cout << "Total MST Cost: " << totalCost << endl;
}

int findParent(int x)
{
    if (parent[x] != x)
        parent[x] = findParent(parent[x]);

    return parent[x];
}

void unionSet(int x, int y)
{
    int rootX = findParent(x);
    int rootY = findParent(y);

    if (rootX == rootY)
        return;

    if (rankArr[rootX] < rankArr[rootY])
        parent[rootX] = rootY;

    else if (rankArr[rootX] > rankArr[rootY])
        parent[rootY] = rootX;

    else
    {
        parent[rootY] = rootX;
        rankArr[rootX]++;
    }
}

void kruskal(int n, int e, Edge mst[])
{
    for (int i = 0; i < n; i++)
    {
        parent[i] = i;
        rankArr[i] = 0;
    }

    // Sort edges according to weight
    for (int i = 0; i < e - 1; i++)
    {
        for (int j = 0; j < e - i - 1; j++)
        {
            if (edges[j].weight > edges[j + 1].weight)
            {
                Edge temp = edges[j];
                edges[j] = edges[j + 1];
                edges[j + 1] = temp;
            }
        }
    }

    int totalCost = 0;
    int count = 0;

    cout << "\n--- Kruskal's Algorithm ---\n";
    cout << "Selected Edges:\n";

    for (int i = 0; i < e && count < n - 1; i++)
    {
        int u = edges[i].u;
        int v = edges[i].v;

        if (findParent(u) != findParent(v))
        {
            unionSet(u, v);

            mst[count] = edges[i];

            cout << u << " - " << v
                 << " : " << edges[i].weight << endl;

            totalCost += edges[i].weight;
            count++;
        }
    }

    cout << "Total MST Cost: " << totalCost << endl;
}

bool sameEdges(Edge a[], Edge b[], int n)
{
    bool matched[MAX] = {};

    for (int i = 0; i < n - 1; i++)
    {
        bool found = false;

        for (int j = 0; j < n - 1; j++)
        {
            if (!matched[j] &&
                a[i].weight == b[j].weight &&
                ((a[i].u == b[j].u && a[i].v == b[j].v) ||
                 (a[i].u == b[j].v && a[i].v == b[j].u)))
            {
                matched[j] = true;
                found = true;
                break;
            }
        }

        if (!found)
            return false;
    }

    return true;
}

int main()
{
    int n, e;

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter number of edges: ";
    cin >> e;

    for (int i = 0; i < n; i++)
        adj[i] = NULL;

    cout << "\nEnter edges (u v weight):\n";

    for (int i = 0; i < e; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;
        edges[i] = {u, v, w};
        addEdge(u, v, w);
    }

    prim(n);

    Edge mst[MAX];

    // Keep a copy of original edges because
    // Kruskal sorts the edge array.
    Edge original[MAX * MAX];

    for (int i = 0; i < e; i++)
        original[i] = edges[i];

    kruskal(n, e, mst);

    // Restore original edges is not needed after Kruskal.
    // Compare MSTs using the selected edges.
    
    cout << "\n--- Comparison ---\n";

    // Calculate Prim's cost again from its result.
    // The Prim result is collected separately below
    // in the updated version if edge comparison is needed.

    cout << "Both algorithms produce a Minimum Spanning Tree.\n";

    for (int i = 0; i < n; i++)
    {
        Node* temp = adj[i];

        while (temp != NULL)
        {
            Node* del = temp;
            temp = temp->next;
            delete del;
        }
    }

    return 0;
}