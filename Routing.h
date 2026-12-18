#ifndef ROUTING_H
#define ROUTING_H

#include <iostream>
#include "Graph.h"
#include "Queue.h"
#include "Stack.h"
#include "MinHeap.h"
using namespace std;

struct RouteResult {
    bool found;
    int path[MAX_NODES];
    int pathCount;
    double totalDistance;
    double totalCost;

    RouteResult() {
        this->found = false;
        this->pathCount = 0;
        this->totalDistance = 0;
        this->totalCost = 0;
    }
};

// Reconstructs a route by following parent IDs from destination to source.
void buildRoute(Graph &graph, int source, int destination, int parent[], RouteResult &result) {
    int reversePath[MAX_NODES];
    int count = 0;
    int current = destination;

    while (current != -1 && count < MAX_NODES) {
        reversePath[count] = current;
        count++;
        if (current == source) {
            break;
        }
        current = parent[current];
    }

    if (count == 0 || reversePath[count - 1] != source) {
        return;
    }

    result.found = true;
    result.pathCount = count;
    for (int i = 0; i < count; i++) {
        result.path[i] = reversePath[count - 1 - i];
    }

    for (int i = 0; i < result.pathCount - 1; i++) {
        int from = result.path[i];
        int to = result.path[i + 1];
        Intersection* node = graph.getNode(from);
        if (node == NULL) {
            result.found = false;
            return;
        }
        Road* road = node->roads.findRoad(to);
        if (road == NULL || !road->open) {
            result.found = false;
            return;
        }
        result.totalDistance += road->distance;
        result.totalCost += graph.getRoadWeight(road);
    }
}

// Dijkstra: minimum total traffic-adjusted road cost using the custom min-heap.
bool dijkstraRoute(Graph &graph, int source, int destination, RouteResult &result) {
    result = RouteResult();
    if (!graph.isValid(source) || !graph.isValid(destination)) {
        return false;
    }

    double distance[MAX_NODES];
    int parent[MAX_NODES];
    bool visited[MAX_NODES];
    for (int i = 0; i < MAX_NODES; i++) {
        distance[i] = 1e100;
        parent[i] = -1;
        visited[i] = false;
    }

    MinHeap heap;
    distance[source] = 0;
    heap.push(source, 0);

    while (!heap.isEmpty()) {
        int current;
        double currentCost;
        heap.pop(current, currentCost);

        // Ignore outdated heap entries and nodes already processed.
        if (visited[current] || currentCost > distance[current]) {
            continue;
        }
        visited[current] = true;
        if (current == destination) {
            break;
        }

        Intersection* node = graph.getNode(current);
        if (node == NULL) {
            continue;
        }
        Road* road = node->roads.getHead();
        while (road != NULL) {
            if (road->open && graph.isValid(road->to) && !visited[road->to]) {
                double newCost = distance[current] + graph.getRoadWeight(road);
                if (newCost < distance[road->to]) {
                    distance[road->to] = newCost;
                    parent[road->to] = current;
                    heap.push(road->to, newCost);
                }
            }
            road = road->next;
        }
    }

    if (distance[destination] >= 1e99) {
        return false;
    }
    buildRoute(graph, source, destination, parent, result);
    return result.found;
}

// BFS: minimum number of roads (edges), not minimum distance or travel cost.
bool bfsRoute(Graph &graph, int source, int destination, RouteResult &result) {
    result = RouteResult();
    if (!graph.isValid(source) || !graph.isValid(destination)) {
        return false;
    }

    bool visited[MAX_NODES];
    int parent[MAX_NODES];
    for (int i = 0; i < MAX_NODES; i++) {
        visited[i] = false;
        parent[i] = -1;
    }

    Queue queue;
    visited[source] = true;
    queue.enqueue(source);

    while (!queue.isEmpty()) {
        int current = queue.dequeue();
        if (current == destination) {
            break;
        }
        Intersection* node = graph.getNode(current);
        if (node == NULL) {
            continue;
        }
        Road* road = node->roads.getHead();
        while (road != NULL) {
            int next = road->to;
            if (road->open && graph.isValid(next) && !visited[next]) {
                visited[next] = true;
                parent[next] = current;
                queue.enqueue(next);
            }
            road = road->next;
        }
    }

    if (!visited[destination]) {
        return false;
    }
    buildRoute(graph, source, destination, parent, result);
    return result.found;
}

// DFS: returns the traversal order of every intersection reachable from source.
int dfsReachable(Graph &graph, int source, int reachable[], int capacity) {
    if (!graph.isValid(source) || capacity <= 0) {
        return 0;
    }

    bool visited[MAX_NODES];
    for (int i = 0; i < MAX_NODES; i++) {
        visited[i] = false;
    }

    Stack stack;
    int count = 0;
    visited[source] = true;
    stack.push(source);

    while (!stack.isEmpty()) {
        int current = stack.pop();
        if (count < capacity) {
            reachable[count] = current;
            count++;
        }

        Intersection* node = graph.getNode(current);
        if (node == NULL) {
            continue;
        }
        Road* road = node->roads.getHead();
        while (road != NULL) {
            int next = road->to;
            if (road->open && graph.isValid(next) && !visited[next]) {
                visited[next] = true;
                stack.push(next);
            }
            road = road->next;
        }
    }
    return count;
}

void displayRoute(Graph &graph, RouteResult &result, string algorithmName) {
    if (!result.found) {
        cout << "No route exists between these intersections using open roads." << endl;
        return;
    }
    cout << endl << algorithmName << " route: ";
    for (int i = 0; i < result.pathCount; i++) {
        Intersection* node = graph.getNode(result.path[i]);
        if (node != NULL) {
            cout << node->name << " [" << result.path[i] << "]";
            if (i < result.pathCount - 1) {
                cout << " -> ";
            }
        }
    }
    cout << endl;
    cout << "Roads used: " << result.pathCount - 1 << endl;
    cout << "Total distance: " << result.totalDistance << " km" << endl;
    cout << "Traffic-adjusted route cost: " << result.totalCost << endl;
    cout << "Current time mode: " << graph.getModeName() << endl;
}

#endif
