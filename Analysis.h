#ifndef ANALYSIS_H
#define ANALYSIS_H

#include <iostream>
#include "Graph.h"
#include "Queue.h"
using namespace std;

struct RoadInfo {
    int from;
    int to;
    int traffic;
    double distance;
    double cost;
};

// Collects each undirected road once and sorts roads by traffic level.
void showTopCongestedRoads(Graph &graph, int k) {
    RoadInfo roads[MAX_NODES * MAX_NODES / 2];
    int count = 0;

    for (int i = 0; i < graph.getNodeCount(); i++) {
        Intersection* node = graph.getNode(i);
        if (node == NULL) {
            continue;
        }
        Road* current = node->roads.getHead();
        while (current != NULL) {
            if (current->to > i && current->open && graph.isValid(current->to)) {
                roads[count].from = i;
                roads[count].to = current->to;
                roads[count].traffic = current->traffic;
                roads[count].distance = current->distance;
                roads[count].cost = graph.getRoadWeight(current);
                count++;
            }
            current = current->next;
        }
    }

    if (count == 0) {
        cout << "No open roads available for congestion analysis." << endl;
        return;
    }

    // Selection sort: highest traffic first; higher road cost breaks ties.
    for (int i = 0; i < count - 1; i++) {
        int best = i;
        for (int j = i + 1; j < count; j++) {
            if (roads[j].traffic > roads[best].traffic ||
                (roads[j].traffic == roads[best].traffic && roads[j].cost > roads[best].cost)) {
                best = j;
            }
        }
        if (best != i) {
            RoadInfo temp = roads[i];
            roads[i] = roads[best];
            roads[best] = temp;
        }
    }

    if (k > count) {
        k = count;
    }
    cout << endl << "Top " << k << " congested open roads (traffic level first):" << endl;
    for (int i = 0; i < k; i++) {
        Intersection* a = graph.getNode(roads[i].from);
        Intersection* b = graph.getNode(roads[i].to);
        cout << i + 1 << ". " << a->name << " <-> " << b->name
             << " | Traffic: " << roads[i].traffic << "/5"
             << " | Distance: " << roads[i].distance << " km"
             << " | Cost: " << roads[i].cost << endl;
    }
}

void showBusiestIntersection(Graph &graph) {
    int busiest = -1;
    int highestDegree = -1;

    for (int i = 0; i < graph.getNodeCount(); i++) {
        Intersection* node = graph.getNode(i);
        if (node == NULL) {
            continue;
        }
        int degree = 0;
        Road* current = node->roads.getHead();
        while (current != NULL) {
            if (current->open && graph.isValid(current->to)) {
                degree++;
            }
            current = current->next;
        }
        if (degree > highestDegree) {
            highestDegree = degree;
            busiest = i;
        }
    }

    if (busiest == -1) {
        cout << "No intersections available." << endl;
        return;
    }
    Intersection* node = graph.getNode(busiest);
    cout << endl << "Busiest intersection: " << node->name << " [" << busiest << "]"
         << " with " << highestDegree << " open connected roads." << endl;
}

void showConnectedComponents(Graph &graph) {
    bool visited[MAX_NODES];
    for (int i = 0; i < MAX_NODES; i++) {
        visited[i] = false;
    }

    int components = 0;
    for (int i = 0; i < graph.getNodeCount(); i++) {
        if (!graph.isValid(i) || visited[i]) {
            continue;
        }
        components++;
        Queue queue;
        queue.enqueue(i);
        visited[i] = true;
        cout << "Component " << components << ": ";

        bool first = true;
        while (!queue.isEmpty()) {
            int current = queue.dequeue();
            Intersection* node = graph.getNode(current);
            if (node == NULL) {
                continue;
            }
            if (!first) {
                cout << ", ";
            }
            cout << node->name << " [" << current << "]";
            first = false;

            Road* road = node->roads.getHead();
            while (road != NULL) {
                if (road->open && graph.isValid(road->to) && !visited[road->to]) {
                    visited[road->to] = true;
                    queue.enqueue(road->to);
                }
                road = road->next;
            }
        }
        cout << endl;
    }

    cout << "Total connected components: " << components << endl;
}

void bridgeDFS(Graph &graph, int current, int parent, int discovery[], int low[], int &timer, int bridges[][2], int &bridgeCount) {
    discovery[current] = low[current] = ++timer;
    Intersection* node = graph.getNode(current);
    if (node == NULL) {
        return;
    }

    Road* road = node->roads.getHead();
    while (road != NULL) {
        int next = road->to;
        if (road->open && graph.isValid(next)) {
            if (discovery[next] == 0) {
                bridgeDFS(graph, next, current, discovery, low, timer, bridges, bridgeCount);
                if (low[next] < low[current]) {
                    low[current] = low[next];
                }
                if (low[next] > discovery[current]) {
                    if (bridgeCount < MAX_NODES * MAX_NODES / 2) {
                        bridges[bridgeCount][0] = current;
                        bridges[bridgeCount][1] = next;
                        bridgeCount++;
                    }
                }
            }
            else if (next != parent && discovery[next] < low[current]) {
                low[current] = discovery[next];
            }
        }
        road = road->next;
    }
}

void showBridgeRoads(Graph &graph) {
    int discovery[MAX_NODES];
    int low[MAX_NODES];
    int bridges[MAX_NODES * MAX_NODES / 2][2];
    int bridgeCount = 0;
    int timer = 0;

    for (int i = 0; i < MAX_NODES; i++) {
        discovery[i] = 0;
        low[i] = 0;
    }

    for (int i = 0; i < graph.getNodeCount(); i++) {
        if (graph.isValid(i) && discovery[i] == 0) {
            bridgeDFS(graph, i, -1, discovery, low, timer, bridges, bridgeCount);
        }
    }

    cout << endl << "Critical bridge roads:" << endl;
    if (bridgeCount == 0) {
        cout << "No bridge roads found. The connected network has no single-road bottleneck." << endl;
        return;
    }
    for (int i = 0; i < bridgeCount; i++) {
        Intersection* a = graph.getNode(bridges[i][0]);
        Intersection* b = graph.getNode(bridges[i][1]);
        if (a != NULL && b != NULL) {
            cout << a->name << " [" << bridges[i][0] << "] <-> "
                 << b->name << " [" << bridges[i][1] << "]" << endl;
        }
    }
    cout << "Total bridge roads: " << bridgeCount << endl;
}

void showNetworkStatistics(Graph &graph) {
    int intersections = graph.getActiveCount();
    int roads = 0;
    int closedRoads = 0;
    double totalDistance = 0;
    double totalTraffic = 0;

    for (int i = 0; i < graph.getNodeCount(); i++) {
        Intersection* node = graph.getNode(i);
        if (node == NULL) {
            continue;
        }
        Road* current = node->roads.getHead();
        while (current != NULL) {
            if (current->to > i && graph.isValid(current->to)) {
                roads++;
                totalDistance += current->distance;
                totalTraffic += current->traffic;
                if (!current->open) {
                    closedRoads++;
                }
            }
            current = current->next;
        }
    }

    cout << endl << "===== NETWORK STATISTICS =====" << endl;
    cout << "Active intersections: " << intersections << endl;
    cout << "Total roads: " << roads << endl;
    cout << "Open roads: " << roads - closedRoads << endl;
    cout << "Closed roads: " << closedRoads << endl;
    if (roads > 0) {
        cout << "Average road distance: " << totalDistance / roads << " km" << endl;
        cout << "Average traffic level: " << totalTraffic / roads << "/5" << endl;
    }
    else {
        cout << "Average road distance: N/A" << endl;
        cout << "Average traffic level: N/A" << endl;
    }
    cout << "Time mode: " << graph.getModeName() << endl;
}

#endif
