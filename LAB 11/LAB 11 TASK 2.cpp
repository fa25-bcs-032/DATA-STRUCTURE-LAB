// Lab 11 - Task 2
// Breadth First Search (BFS) on a graph stored as an Adjacency Matrix.
// BFS visits the starting vertex, then all its neighbours, then their neighbours,
// level by level, using a queue.

#include <iostream>                              // needed for cin and cout
using namespace std;                             // so we don't have to write std:: every time

const int MAX = 20;                              // the most vertices the graph can have
int adj[MAX][MAX];                               // adjacency matrix
bool visited[MAX];                               // which vertices have been visited
int V;                                           // number of vertices

// ---------------- simple array queue ----------------
int que[MAX];                                    // holds the vertices waiting to be explored
int front = 0, rear = -1;                        // front and rear indexes

void enqueue(int x) { que[++rear] = x; }         // add at the rear
int dequeue() { return que[front++]; }           // remove from the front
bool isEmpty() { return front > rear; }          // empty when front passes rear

void BFS(int start)
{
    for (int i = 0; i < V; i++)                  // nothing visited yet
        visited[i] = false;

    visited[start] = true;                       // mark the start vertex
    enqueue(start);                              // and put it in the queue

    while (!isEmpty())                           // while there are vertices to explore
    {
        int u = dequeue();                       // take the next one
        cout << u << " ";                        // print it

        for (int v = 0; v < V; v++)              // check every possible neighbour
        {
            if (adj[u][v] == 1 && !visited[v])   // an edge to an unvisited vertex
            {
                visited[v] = true;               // mark it now so it is not added twice
                enqueue(v);                      // explore it later
            }
        }
    }
    cout << endl;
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

    for (int i = 0; i < V; i++)                  // no edges to begin with
        for (int j = 0; j < V; j++)
            adj[i][j] = 0;

    for (int i = 0; i < E; i++)                  // read every edge
    {
        cout << "Enter edge " << i + 1 << " (u v): ";
        cin >> u >> v;
        if (u < 0 || u >= V || v < 0 || v >= V)  // check the vertex numbers
        {
            cout << "Invalid edge, vertices must be 0 to " << V - 1 << endl;
            i--;                                 // ask again
            continue;
        }
        adj[u][v] = 1;                           // edge u -> v
        if (type != 'y' && type != 'Y')          // undirected
            adj[v][u] = 1;                       // edge v -> u too
    }

    cout << "\nAdjacency Matrix:" << endl;       // show the matrix
    for (int i = 0; i < V; i++)
    {
        for (int j = 0; j < V; j++)
            cout << adj[i][j] << " ";
        cout << endl;
    }

    cout << "\nEnter starting vertex for BFS: ";
    cin >> start;
    while (start < 0 || start >= V)              // starting vertex must exist
    {
        cout << "Invalid vertex, enter 0 to " << V - 1 << ": ";
        cin >> start;
    }

    cout << "BFS from " << start << ": ";
    BFS(start);                                  // run BFS

    return 0;                                    // tell the system the program ended fine
}
