#ifndef ANALYSIS_H
#define ANALYSIS_H

#include <iostream>
#include "Graph.h"
#include "Queue.h"

struct RoadInfo {
    int from;
    int to;
    int traffic;
    double distance;
    double cost;
};

void showTopCongestedRoads(Graph &graph, int k) {
    if (k <= 0) {
        std::cout << "Please request at least one road." << std::endl;
        return;
    }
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
        std::cout << "No open roads available for congestion analysis." << std::endl;
        return;
    }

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
    std::cout << std::endl << "Top " << k << " congested open roads (traffic level first):" << std::endl;
    for (int i = 0; i < k; i++) {
        Intersection* a = graph.getNode(roads[i].from);
        Intersection* b = graph.getNode(roads[i].to);
        std::cout << i + 1 << ". " << a->name << " <-> " << b->name
             << " | Traffic: " << roads[i].traffic << "/5"
             << " | Distance: " << roads[i].distance << " km"
             << " | Cost: " << roads[i].cost << std::endl;
    }
}

void showMostConnectedIntersection(Graph &graph) {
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
        std::cout << "No intersections available." << std::endl;
        return;
    }
    Intersection* node = graph.getNode(busiest);
    std::cout << std::endl << "Most connected intersection: " << node->name << " [" << busiest << "]"
         << " with " << highestDegree << " open connected roads." << std::endl;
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
        std::cout << "Component " << components << ": ";

        bool first = true;
        while (!queue.isEmpty()) {
            int current = queue.dequeue();
            Intersection* node = graph.getNode(current);
            if (node == NULL) {
                continue;
            }
            if (!first) {
                std::cout << ", ";
            }
            std::cout << node->name << " [" << current << "]";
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
        std::cout << std::endl;
    }

    std::cout << "Total connected components: " << components << std::endl;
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

    std::cout << std::endl << "===== NETWORK STATISTICS =====" << std::endl;
    std::cout << "Active intersections: " << intersections << std::endl;
    std::cout << "Total roads: " << roads << std::endl;
    std::cout << "Open roads: " << roads - closedRoads << std::endl;
    std::cout << "Closed roads: " << closedRoads << std::endl;
    if (roads > 0) {
        std::cout << "Average road distance: " << totalDistance / roads << " km" << std::endl;
        std::cout << "Average traffic level: " << totalTraffic / roads << "/5" << std::endl;
    }
    else {
        std::cout << "Average road distance: N/A" << std::endl;
        std::cout << "Average traffic level: N/A" << std::endl;
    }
    std::cout << "Time mode: " << graph.getModeName() << std::endl;
}

#endif
