#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <string>
#include <cstdlib>
#include "Intersection.h"
using namespace std;

const int MAX_NODES = 100;

class Graph {
private:
    Intersection* nodes[MAX_NODES];
    int nodeCount;
    int timeMode;

public:
    Graph() {
        this->nodeCount = 0;
        this->timeMode = 2;
        for (int i = 0; i < MAX_NODES; i++) {
            this->nodes[i] = NULL;
        }
    }

    ~Graph() {
        this->clear();
    }

    void clear() {
        for (int i = 0; i < this->nodeCount; i++) {
            delete this->nodes[i];
            this->nodes[i] = NULL;
        }
        this->nodeCount = 0;
        this->timeMode = 2;
    }

    int getNodeCount() {
        return this->nodeCount;
    }

    int getMaxNodes() {
        return MAX_NODES;
    }

    bool isValid(int id) {
        if (id < 0 || id >= this->nodeCount) {
            return false;
        }
        return this->nodes[id]->active;
    }

    Intersection* getNode(int id) {
        if (!this->isValid(id)) {
            return NULL;
        }
        return this->nodes[id];
    }

    int getActiveCount() {
        int total = 0;
        for (int i = 0; i < this->nodeCount; i++) {
            if (this->nodes[i]->active) {
                total++;
            }
        }
        return total;
    }

    int findByName(string name) {
        for (int i = 0; i < this->nodeCount; i++) {
            if (this->nodes[i]->active && this->nodes[i]->name == name) {
                return i;
            }
        }
        return -1;
    }

    int addIntersection(string name) {
        if (name == "") {
            cout << "Name cannot be empty." << endl;
            return -1;
        }
        if (this->nodeCount == MAX_NODES) {
            cout << "Map is full. Maximum intersections reached." << endl;
            return -1;
        }
        if (this->findByName(name) != -1) {
            cout << "An intersection with this name already exists." << endl;
            return -1;
        }
        int id = this->nodeCount;
        this->nodes[id] = new Intersection(id, name);
        this->nodeCount++;
        return id;
    }

    bool loadNode(string name, bool active) {
        if (this->nodeCount == MAX_NODES) {
            return false;
        }
        if (active && (name == "" || this->findByName(name) != -1)) {
            return false;
        }
        int id = this->nodeCount;
        this->nodes[id] = new Intersection(id, name);
        this->nodes[id]->active = active;
        this->nodeCount++;
        return true;
    }

    bool removeIntersection(int id) {
        if (!this->isValid(id)) {
            cout << "Invalid intersection ID." << endl;
            return false;
        }
        for (int i = 0; i < this->nodeCount; i++) {
            if (this->nodes[i]->active && i != id) {
                this->nodes[i]->roads.removeRoad(id);
            }
        }
        this->nodes[id]->roads.clear();
        this->nodes[id]->active = false;
        return true;
    }

    bool addRoad(int a, int b, double distance, int traffic) {
        if (!this->isValid(a) || !this->isValid(b)) {
            cout << "One or both intersections do not exist." << endl;
            return false;
        }
        if (a == b) {
            cout << "A road cannot connect an intersection to itself." << endl;
            return false;
        }
        if (distance <= 0) {
            cout << "Distance must be greater than 0." << endl;
            return false;
        }
        if (traffic < 1 || traffic > 5) {
            cout << "Traffic level must be between 1 and 5." << endl;
            return false;
        }
        if (this->nodes[a]->roads.findRoad(b) != NULL) {
            cout << "A road between these intersections already exists." << endl;
            return false;
        }
        this->nodes[a]->roads.addRoad(b, distance, traffic);
        this->nodes[b]->roads.addRoad(a, distance, traffic);
        return true;
    }

    bool addRoadRaw(int a, int b, double distance, int traffic, bool open) {
        if (!this->isValid(a) || !this->isValid(b) || a == b) {
            return false;
        }
        if (distance <= 0 || traffic < 1 || traffic > 5) {
            return false;
        }
        if (this->nodes[a]->roads.findRoad(b) != NULL) {
            return false;
        }
        this->nodes[a]->roads.addRoad(b, distance, traffic);
        this->nodes[b]->roads.addRoad(a, distance, traffic);
        this->nodes[a]->roads.findRoad(b)->open = open;
        this->nodes[b]->roads.findRoad(a)->open = open;
        return true;
    }

    bool removeRoad(int a, int b) {
        if (!this->isValid(a) || !this->isValid(b)) {
            cout << "One or both intersections do not exist." << endl;
            return false;
        }
        if (this->nodes[a]->roads.findRoad(b) == NULL) {
            cout << "No road exists between these intersections." << endl;
            return false;
        }
        this->nodes[a]->roads.removeRoad(b);
        this->nodes[b]->roads.removeRoad(a);
        return true;
    }

    bool setRoadStatus(int a, int b, bool open) {
        if (!this->isValid(a) || !this->isValid(b)) {
            cout << "One or both intersections do not exist." << endl;
            return false;
        }
        Road* r1 = this->nodes[a]->roads.findRoad(b);
        Road* r2 = this->nodes[b]->roads.findRoad(a);
        if (r1 == NULL || r2 == NULL) {
            cout << "No road exists between these intersections." << endl;
            return false;
        }
        r1->open = open;
        r2->open = open;
        return true;
    }

    bool setTraffic(int a, int b, int level) {
        if (!this->isValid(a) || !this->isValid(b)) {
            cout << "One or both intersections do not exist." << endl;
            return false;
        }
        if (level < 1 || level > 5) {
            cout << "Traffic level must be between 1 and 5." << endl;
            return false;
        }
        Road* r1 = this->nodes[a]->roads.findRoad(b);
        Road* r2 = this->nodes[b]->roads.findRoad(a);
        if (r1 == NULL || r2 == NULL) {
            cout << "No road exists between these intersections." << endl;
            return false;
        }
        r1->traffic = level;
        r2->traffic = level;
        return true;
    }

    void randomizeTraffic() {
        for (int i = 0; i < this->nodeCount; i++) {
            if (!this->nodes[i]->active) {
                continue;
            }
            Road* current = this->nodes[i]->roads.getHead();
            while (current != NULL) {
                if (current->to > i) {
                    int level = rand() % 5 + 1;
                    current->traffic = level;
                    this->nodes[current->to]->roads.findRoad(i)->traffic = level;
                }
                current = current->next;
            }
        }
    }

    bool setTimeMode(int mode) {
        if (mode < 1 || mode > 4) {
            return false;
        }
        this->timeMode = mode;
        return true;
    }

    int getTimeMode() {
        return this->timeMode;
    }

    string getModeName() {
        if (this->timeMode == 1) {
            return "Night";
        }
        if (this->timeMode == 2) {
            return "Normal";
        }
        if (this->timeMode == 3) {
            return "Morning Rush";
        }
        return "Evening Rush";
    }

    double getModeFactor() {
        if (this->timeMode == 1) {
            return 0.5;
        }
        if (this->timeMode == 2) {
            return 1.0;
        }
        if (this->timeMode == 3) {
            return 1.5;
        }
        return 1.8;
    }

    double getRoadWeight(Road* road) {
        if (road == NULL) {
            return -1;
        }
        return road->getWeight(this->getModeFactor());
    }

    int getRoadCount() {
        int total = 0;
        for (int i = 0; i < this->nodeCount; i++) {
            if (this->nodes[i]->active) {
                total = total + this->nodes[i]->roads.getCount();
            }
        }
        return total / 2;
    }

    void display() {
        if (this->getActiveCount() == 0) {
            cout << "The map is empty." << endl;
            return;
        }
        cout << "Intersections: " << this->getActiveCount() << "  Roads: " << this->getRoadCount() << "  Mode: " << this->getModeName() << endl;
        for (int i = 0; i < this->nodeCount; i++) {
            if (!this->nodes[i]->active) {
                continue;
            }
            cout << "[" << i << "] " << this->nodes[i]->name << " :";
            Road* current = this->nodes[i]->roads.getHead();
            if (current == NULL) {
                cout << " no roads";
            }
            while (current != NULL) {
                cout << " -> " << this->nodes[current->to]->name << "(" << current->distance << "km, traffic " << current->traffic << ", cost " << this->getRoadWeight(current);
                if (!current->open) {
                    cout << ", CLOSED";
                }
                cout << ")";
                current = current->next;
            }
            cout << endl;
        }
    }
};

#endif
