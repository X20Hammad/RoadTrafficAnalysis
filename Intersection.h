#ifndef INTERSECTION_H
#define INTERSECTION_H

#include <string>
#include "RoadList.h"
using namespace std;

class Intersection {
public:
    int id;
    string name;
    bool active;
    RoadList roads;

    Intersection(int id, string name) {
        this->id = id;
        this->name = name;
        this->active = true;
    }
};

#endif
