#ifndef INCIDENTMANAGER_H
#define INCIDENTMANAGER_H

#include <iostream>
#include <string>
#include "Graph.h"
#include "Stack.h"

const int MAX_INCIDENTS = 200;

struct Incident {
    int from;
    int to;
    bool previousOpen;
    bool newOpen;
    bool undone;
    std::string description;
};

class IncidentManager {
private:
    Incident records[MAX_INCIDENTS];
    int count;
    Stack undoStack;

public:
    IncidentManager() {
        this->count = 0;
    }

    void clearHistory() {
        this->count = 0;
        while (!this->undoStack.isEmpty()) {
            this->undoStack.pop();
        }
    }

    bool changeRoadStatus(Graph &graph, int from, int to, bool open, std::string description) {
        if (!graph.isValid(from) || !graph.isValid(to)) {
            std::cout << "One or both intersections do not exist." << std::endl;
            return false;
        }

        Intersection* first = graph.getNode(from);
        Road* road = first->roads.findRoad(to);
        if (road == NULL) {
            std::cout << "No road exists between these intersections." << std::endl;
            return false;
        }
        if (road->open == open) {
            std::cout << (open ? "This road is already open." : "This road is already closed.") << std::endl;
            return false;
        }
        if (this->count == MAX_INCIDENTS) {
            std::cout << "Incident history is full. Clear or restart the program." << std::endl;
            return false;
        }

        Incident item;
        item.from = from;
        item.to = to;
        item.previousOpen = road->open;
        item.newOpen = open;
        item.undone = false;
        item.description = description;

        if (!graph.setRoadStatus(from, to, open)) {
            return false;
        }

        this->records[this->count] = item;
        this->undoStack.push(this->count);
        this->count++;

        std::cout << "Incident recorded. Road is now " << (open ? "OPEN" : "CLOSED") << "." << std::endl;
        return true;
    }

    bool undoLast(Graph &graph) {
        if (this->undoStack.isEmpty()) {
            std::cout << "There is no incident to undo." << std::endl;
            return false;
        }

        int index = this->undoStack.peek();
        Incident* item = &this->records[index];
        if (!graph.setRoadStatus(item->from, item->to, item->previousOpen)) {
            std::cout << "Undo unavailable: the road may have been removed." << std::endl;
            return false;
        }

        this->undoStack.pop();
        item->undone = true;
        std::cout << "Last incident undone. Road is now "
             << (item->previousOpen ? "OPEN" : "CLOSED") << "." << std::endl;
        return true;
    }

    void showLog(Graph &graph) {
        if (this->count == 0) {
            std::cout << "No incidents have been recorded." << std::endl;
            return;
        }

        std::cout << std::endl << "===== INCIDENT LOG =====" << std::endl;
        for (int i = 0; i < this->count; i++) {
            Incident* item = &this->records[i];
            Intersection* from = graph.getNode(item->from);
            Intersection* to = graph.getNode(item->to);

            std::cout << i + 1 << ". ";
            if (from != NULL && to != NULL) {
                std::cout << from->name << " <-> " << to->name;
            }
            else {
                std::cout << "Intersection " << item->from << " <-> " << item->to;
            }
            std::cout << " | " << (item->newOpen ? "ROAD REOPENED" : "ROAD CLOSED")
                 << " | " << item->description
                 << " | " << (item->undone ? "UNDONE" : "APPLIED") << std::endl;
        }
    }
};

#endif
