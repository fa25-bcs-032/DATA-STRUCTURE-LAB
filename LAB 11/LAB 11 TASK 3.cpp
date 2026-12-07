// Lab 11 - Task 3
// Graph part of the project: City Route Finder
// Cities are vertices, roads are weighted edges (distance in km), stored in an adjacency matrix.
// Features:
//   1. Show all roads (adjacency matrix)
//   2. DFS and BFS from any city (which cities can be reached)
//   3. Dijkstra's algorithm: shortest distance and route from one city to all others

#include <iostream>                              // needed for cin and cout
#include <string>                                // needed for string
using namespace std;                             // so we don't have to write std:: every time

const int MAX = 20;                              // most cities allowed
const int INF = 999999;                          // "infinity", means no path found yet

string city[MAX];                                // city names
int dist[MAX][MAX];                              // dist[u][v] = road length, 0 means no road
int V;                                           // number of cities
bool visited[MAX];                               // used by DFS and BFS

void showRoads()                                 // prints the weighted adjacency matrix
{
    cout << "\nRoad map (km, 0 = no direct road):" << endl;
    for (int i = 0; i < V; i++)
    {
        cout << i << "." << city[i] << ": ";
        for (int j = 0; j < V; j++)
            cout << dist[i][j] << "\t";
        cout << endl;
    }
}

void DFS(int u)                                  // recursive DFS
{
    visited[u] = true;
    cout << city[u] << " ";
    for (int v = 0; v < V; v++)
        if (dist[u][v] != 0 && !visited[v])      // road exists and city not visited
            DFS(v);
}

void BFS(int start)                              // BFS using an array queue
{
    int que[MAX], front = 0, rear = -1;
    for (int i = 0; i < V; i++) visited[i] = false;

    visited[start] = true;
    que[++rear] = start;
    while (front <= rear)                        // queue not empty
    {
        int u = que[front++];
        cout << city[u] << " ";
        for (int v = 0; v < V; v++)
            if (dist[u][v] != 0 && !visited[v])
            {
                visited[v] = true;
                que[++rear] = v;
            }
    }
}

void printPath(int parent[], int v)              // prints the route from source to v
{
    if (parent[v] == -1)                         // reached the source
    {
        cout << city[v];
        return;
    }
    printPath(parent, parent[v]);                // first print the route to the parent
    cout << " -> " << city[v];                   // then this city
}

void dijkstra(int src)                           // shortest distance from src to every city
{
    int d[MAX];                                  // best known distance from src
    bool done[MAX];                              // true when the shortest distance is final
    int parent[MAX];                             // previous city on the shortest route

    for (int i = 0; i < V; i++)                  // start: everything is unknown
    {
        d[i] = INF;
        done[i] = false;
        parent[i] = -1;
    }
    d[src] = 0;                                  // distance to itself is 0

    for (int count = 0; count < V - 1; count++)  // repeat V-1 times
    {
        int u = -1;                              // pick the closest city that is not done
        for (int i = 0; i < V; i++)
            if (!done[i] && (u == -1 || d[i] < d[u]))
                u = i;

        if (d[u] == INF)                         // the rest can't be reached
            break;
        done[u] = true;                          // u's distance is now final

        for (int v = 0; v < V; v++)              // relax every road out of u
        {
            if (dist[u][v] != 0 && !done[v] && d[u] + dist[u][v] < d[v])
            {
                d[v] = d[u] + dist[u][v];        // found a shorter way to v
                parent[v] = u;                   // coming from u
            }
        }
    }

    cout << "\nShortest routes from " << city[src] << ":" << endl;
    for (int i = 0; i < V; i++)
    {
        if (i == src) continue;
        cout << city[i] << ": ";
        if (d[i] == INF)
            cout << "no route" << endl;
        else
        {
            cout << d[i] << " km   (";
            printPath(parent, i);
            cout << ")" << endl;
        }
    }
}

int readCity()                                   // asks for a city number and checks it
{
    int c;
    cin >> c;
    while (c < 0 || c >= V)
    {
        cout << "Invalid city, enter 0 to " << V - 1 << ": ";
        cin >> c;
    }
    return c;
}

int main()                                       // program starts running from here
{
    int E, u, v, w, choice;

    cout << "Enter number of cities (max " << MAX << "): ";
    cin >> V;
    for (int i = 0; i < V; i++)
    {
        cout << "Name of city " << i << ": ";
        cin >> city[i];                          // one word names, e.g. Islamabad
    }

    for (int i = 0; i < V; i++)                  // no roads yet
        for (int j = 0; j < V; j++)
            dist[i][j] = 0;

    cout << "Enter number of roads: ";
    cin >> E;
    for (int i = 0; i < E; i++)
    {
        cout << "Road " << i + 1 << " (city1 city2 distance): ";
        cin >> u >> v >> w;
        if (u < 0 || u >= V || v < 0 || v >= V || w <= 0)
        {
            cout << "Invalid road, try again" << endl;
            i--;
            continue;
        }
        dist[u][v] = dist[v][u] = w;             // roads go both ways
    }

    do
    {
        cout << "\n===== City Route Finder =====" << endl;
        cout << "1. Show road map" << endl;
        cout << "2. DFS from a city" << endl;
        cout << "3. BFS from a city" << endl;
        cout << "4. Shortest routes (Dijkstra)" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            showRoads();
            break;
        case 2:
            cout << "Start city number: ";
            u = readCity();
            for (int i = 0; i < V; i++) visited[i] = false;
            cout << "DFS: ";
            DFS(u);
            cout << endl;
            break;
        case 3:
            cout << "Start city number: ";
            u = readCity();
            cout << "BFS: ";
            BFS(u);
            cout << endl;
            break;
        case 4:
            cout << "Source city number: ";
            u = readCity();
            dijkstra(u);
            break;
        case 0:
            cout << "Goodbye" << endl;
            break;
        default:
            cout << "Invalid choice" << endl;
        }
    } while (choice != 0);

    return 0;                                    // tell the system the program ended fine
}
