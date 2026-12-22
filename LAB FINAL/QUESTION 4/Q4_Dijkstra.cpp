// Question 4 - Dijkstra's Shortest Path (Racing Game map)
#include <iostream>
#include <string>
using namespace std;

const int V = 7;
const int INF = 999999;

string places[V] = {"Garage", "Downtown", "Harbor", "Highway",
                    "Desert", "Mountain", "Stadium"};

// adjacency matrix, weight = road length in km, 0 = no direct road
int graph[V][V] = {
    // Gar Dow Har Hig Des Mou Sta
    {   0,  4,  7,  0,  0,  0,  0 },   // Garage
    {   4,  0,  2,  5,  0, 10,  0 },   // Downtown
    {   7,  2,  0,  8,  3,  0,  0 },   // Harbor
    {   0,  5,  8,  0,  6,  4,  9 },   // Highway
    {   0,  0,  3,  6,  0,  0, 12 },   // Desert
    {   0, 10,  0,  4,  0,  0,  3 },   // Mountain
    {   0,  0,  0,  9, 12,  3,  0 }    // Stadium
};

// picks the unvisited place with the smallest distance so far
int nearestUnvisited(int dist[], bool visited[]) {
    int best = -1;
    for (int i = 0; i < V; i++) {
        if (!visited[i] && dist[i] != INF) {
            if (best == -1 || dist[i] < dist[best])
                best = i;
        }
    }
    return best;
}

void dijkstra(int source, int dist[], int parent[]) {
    bool visited[V];
    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        parent[i] = -1;
        visited[i] = false;
    }
    dist[source] = 0;

    for (int count = 0; count < V; count++) {
        int u = nearestUnvisited(dist, visited);
        if (u == -1)
            break;      // remaining places cannot be reached
        visited[u] = true;

        // check if going through u gives a shorter route
        for (int v = 0; v < V; v++) {
            if (graph[u][v] != 0 && !visited[v] && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }
}

// goes back to the source first, then prints on the way out
void printPath(int parent[], int v) {
    if (parent[v] != -1) {
        printPath(parent, parent[v]);
        cout << " -> ";
    }
    cout << places[v];
}

int readPlace(string message) {
    int choice;
    cout << message;
    while (!(cin >> choice) || choice < 0 || choice >= V) {
        if (cin.eof())
            return 0;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Enter a number from 0 to " << V - 1 << ": ";
    }
    return choice;
}

int main() {
    cout << "Racing Game Map" << endl;
    for (int i = 0; i < V; i++)
        cout << i << ". " << places[i] << endl;

    int source = readPlace("Select start location: ");
    int target = readPlace("Select finish location: ");

    int dist[V], parent[V];
    dijkstra(source, dist, parent);

    cout << "\nShortest distances from " << places[source] << ":" << endl;
    for (int i = 0; i < V; i++) {
        cout << places[i] << ": ";
        if (dist[i] == INF)
            cout << "not reachable" << endl;
        else
            cout << dist[i] << " km" << endl;
    }

    cout << "\nShortest route: ";
    if (dist[target] == INF)
        cout << "no route available" << endl;
    else {
        printPath(parent, target);
        cout << "\nTotal cost: " << dist[target] << " km" << endl;
    }

    cout << "\nRelevance to project: the game uses this to show the player the" << endl;
    cout << "shortest route to the finish line, and computer controlled cars" << endl;
    cout << "can follow the same route during a race." << endl;
    return 0;
}
