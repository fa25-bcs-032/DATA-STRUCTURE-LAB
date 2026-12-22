// Question 5 - Prim's Minimum Spanning Tree (Racing Game map)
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

// picks the place outside the tree with the cheapest connecting road
int cheapestVertex(int key[], bool inMST[]) {
    int best = -1;
    for (int i = 0; i < V; i++) {
        if (!inMST[i] && key[i] != INF) {
            if (best == -1 || key[i] < key[best])
                best = i;
        }
    }
    return best;
}

int main() {
    int key[V];         // cheapest road that connects each place to the tree
    int parent[V];      // the other end of that road
    bool inMST[V];

    for (int i = 0; i < V; i++) {
        key[i] = INF;
        parent[i] = -1;
        inMST[i] = false;
    }
    key[0] = 0;         // start from the Garage

    int total = 0;
    cout << "Edges selected for the MST:" << endl;

    for (int count = 0; count < V; count++) {
        int u = cheapestVertex(key, inMST);
        if (u == -1) {
            cout << "Graph is not connected, MST is not possible" << endl;
            return 1;
        }
        inMST[u] = true;

        if (parent[u] != -1) {
            cout << places[parent[u]] << " - " << places[u]
                 << "  weight: " << key[u] << " km" << endl;
            total += key[u];
        }

        // only the road weight matters here, not distance from the start
        for (int v = 0; v < V; v++) {
            if (graph[u][v] != 0 && !inMST[v] && graph[u][v] < key[v]) {
                key[v] = graph[u][v];
                parent[v] = u;
            }
        }
    }

    cout << "\nTotal weight of MST: " << total << " km" << endl;

    cout << "\nMeaning in project: this is the minimum length of road needed to" << endl;
    cout << "keep every location of the game map connected. Any extra road is" << endl;
    cout << "only an alternate route or a shortcut." << endl;
    return 0;
}
