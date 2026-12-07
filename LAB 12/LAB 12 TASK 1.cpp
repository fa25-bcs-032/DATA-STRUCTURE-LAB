// Lab 12 - Task 1
// MST part of the project: City Route Finder (continued from Lab 11 Task 3)
// Problem: connect all cities with roads (or cables) using the LEAST total length.
// Solution: Prim's algorithm builds a Minimum Spanning Tree (MST) on the weighted adjacency matrix.
//   1. Start from any city.
//   2. Pick the shortest road that joins a city in the tree to a city not yet in the tree.
//   3. Repeat until every city is in the tree.

#include <iostream>                              // needed for cin and cout
#include <string>                                // needed for string
using namespace std;                             // so we don't have to write std:: every time

const int MAX = 20;                              // most cities allowed
const int INF = 999999;                          // "infinity"

string city[MAX];                                // city names
int dist[MAX][MAX];                              // road lengths, 0 = no road
int V;                                           // number of cities

void primMST(int start)
{
    int key[MAX];                                // cheapest road found so far to join each city
    int parent[MAX];                             // which tree city that cheapest road comes from
    bool inMST[MAX];                             // true once the city is part of the tree

    for (int i = 0; i < V; i++)                  // nothing is in the tree yet
    {
        key[i] = INF;
        parent[i] = -1;
        inMST[i] = false;
    }
    key[start] = 0;                              // the start city is picked first

    for (int count = 0; count < V; count++)      // add one city each round
    {
        int u = -1;                              // city with the smallest key not in the tree
        for (int i = 0; i < V; i++)
            if (!inMST[i] && (u == -1 || key[i] < key[u]))
                u = i;

        if (key[u] == INF)                       // the remaining cities have no road to the tree
        {
            cout << "\nGraph is not connected, MST can't include every city." << endl;
            break;
        }
        inMST[u] = true;                         // add u to the tree

        for (int v = 0; v < V; v++)              // update the keys of u's neighbours
        {
            if (dist[u][v] != 0 && !inMST[v] && dist[u][v] < key[v])
            {
                key[v] = dist[u][v];             // cheaper way to join v
                parent[v] = u;                   // through u
            }
        }
    }

    int total = 0;                               // total length of the MST
    cout << "\nMinimum Spanning Tree (Prim's, starting from " << city[start] << "):" << endl;
    cout << "Road\t\t\tLength" << endl;
    for (int i = 0; i < V; i++)
    {
        if (parent[i] != -1)                     // every city except the start has a parent
        {
            cout << city[parent[i]] << " - " << city[i] << "\t\t" << dist[i][parent[i]] << " km" << endl;
            total += dist[i][parent[i]];
        }
    }
    cout << "Total length = " << total << " km" << endl;
}

int main()                                       // program starts running from here
{
    int E, u, v, w, start;

    cout << "Enter number of cities (max " << MAX << "): ";
    cin >> V;
    for (int i = 0; i < V; i++)
    {
        cout << "Name of city " << i << ": ";
        cin >> city[i];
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

    cout << "Start city number for Prim's: ";
    cin >> start;
    if (start < 0 || start >= V) start = 0;      // fall back to city 0

    primMST(start);                              // build and print the MST

    return 0;                                    // tell the system the program ended fine
}
