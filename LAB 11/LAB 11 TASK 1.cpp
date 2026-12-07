// Lab 11 - Task 1
// Recursive Depth First Search (DFS) on a graph stored as an Adjacency Matrix.
// DFS goes as deep as possible along one path before coming back (backtracking).

#include <iostream>                              // needed for cin and cout
using namespace std;                             // so we don't have to write std:: every time

const int MAX = 20;                              // the most vertices the graph can have
int adj[MAX][MAX];                               // adjacency matrix, adj[u][v] = 1 means an edge u-v
bool visited[MAX];                               // remembers which vertices DFS has already visited
int V;                                           // number of vertices in the graph

void printMatrix()                               // shows the adjacency matrix
{
    cout << "\nAdjacency Matrix:" << endl;
    cout << "   ";
    for (int j = 0; j < V; j++)                  // column numbers
        cout << j << " ";
    cout << endl;
    for (int i = 0; i < V; i++)                  // one row per vertex
    {
        cout << i << ": ";
        for (int j = 0; j < V; j++)
            cout << adj[i][j] << " ";
        cout << endl;
    }
}

void DFS(int u)                                  // visits u, then every unvisited neighbour of u, recursively
{
    visited[u] = true;                           // mark u as visited
    cout << u << " ";                            // print it

    for (int v = 0; v < V; v++)                  // look at every possible neighbour
    {
        if (adj[u][v] == 1 && !visited[v])       // there is an edge and v is not visited yet
            DFS(v);                              // go deeper into v
    }
}

int main()                                       // program starts running from here
{
    int E, u, v, start;                          // edges, edge ends, starting vertex
    char type;                                   // directed or undirected

    cout << "Enter number of vertices (max " << MAX << "): ";
    cin >> V;
    cout << "Is the graph directed? (y/n): ";
    cin >> type;
    cout << "Enter number of edges: ";
    cin >> E;

    for (int i = 0; i < V; i++)                  // start with no edges at all
        for (int j = 0; j < V; j++)
            adj[i][j] = 0;

    for (int i = 0; i < E; i++)                  // read every edge
    {
        cout << "Enter edge " << i + 1 << " (u v): ";
        cin >> u >> v;
        if (u < 0 || u >= V || v < 0 || v >= V)  // vertex numbers must be 0 to V-1
        {
            cout << "Invalid edge, vertices must be 0 to " << V - 1 << endl;
            i--;                                 // ask for this edge again
            continue;
        }
        adj[u][v] = 1;                           // edge from u to v
        if (type != 'y' && type != 'Y')          // undirected graph
            adj[v][u] = 1;                       // edge from v to u as well
    }

    printMatrix();                               // show the matrix

    cout << "\nEnter starting vertex for DFS: ";
    cin >> start;
    while (start < 0 || start >= V)              // starting vertex must exist
    {
        cout << "Invalid vertex, enter 0 to " << V - 1 << ": ";
        cin >> start;
    }

    for (int i = 0; i < V; i++)                  // nothing visited yet
        visited[i] = false;

    cout << "DFS (recursive) from " << start << ": ";
    DFS(start);                                  // run DFS
    cout << endl;

    return 0;                                    // tell the system the program ended fine
}
