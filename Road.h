#ifndef ROAD_H
#define ROAD_H

class Road {
public:
    Road(const Road&) = delete;
    Road& operator=(const Road&) = delete;

    int to;
    double distance;
    int traffic;
    bool open;
    Road* next;

    Road() {
        this->to = -1;
        this->distance = 0;
        this->traffic = 1;
        this->open = true;
        this->next = NULL;
    }

    Road(int destination, double roadDistance, int trafficLevel) {
        this->to = destination;
        this->distance = roadDistance;
        this->traffic = trafficLevel;
        this->open = true;
        this->next = NULL;
    }

    double getWeight(double modeFactor) const {
        return this->distance * (1 + 0.25 * this->traffic * modeFactor);
    }
};

#endif
