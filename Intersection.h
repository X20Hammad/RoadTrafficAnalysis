#ifndef INTERSECTION_H
#define INTERSECTION_H

#include <string>
#include "RoadList.h"

class Intersection {
public:
    int id;
    std::string name;
    bool active;
    RoadList roads;

    Intersection(int nodeId, std::string nodeName) {
        this->id = nodeId;
        this->name = nodeName;
        this->active = true;
    }
};

#endif
