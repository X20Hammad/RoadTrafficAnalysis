#ifndef ROADLIST_H
#define ROADLIST_H

#include <cstddef>
#include "Road.h"

class RoadList {
private:
    Road* head;
    int count;

public:
    RoadList(const RoadList&) = delete;
    RoadList& operator=(const RoadList&) = delete;

    RoadList() {
        this->head = NULL;
        this->count = 0;
    }

    ~RoadList() {
        this->clear();
    }

    void addRoad(int to, double distance, int traffic) {
        Road* newRoad = new Road(to, distance, traffic);
        newRoad->next = this->head;
        this->head = newRoad;
        this->count++;
    }

    bool removeRoad(int to) {
        Road* current = this->head;
        Road* previous = NULL;
        while (current != NULL) {
            if (current->to == to) {
                if (previous == NULL) {
                    this->head = current->next;
                }
                else {
                    previous->next = current->next;
                }
                delete current;
                this->count--;
                return true;
            }
            previous = current;
            current = current->next;
        }
        return false;
    }

    Road* findRoad(int to) {
        Road* current = this->head;
        while (current != NULL) {
            if (current->to == to) {
                return current;
            }
            current = current->next;
        }
        return NULL;
    }

    Road* getHead() {
        return this->head;
    }

    int getCount() {
        return this->count;
    }

    void clear() {
        while (this->head != NULL) {
            Road* temp = this->head;
            this->head = this->head->next;
            delete temp;
        }
        this->count = 0;
    }
};

#endif
