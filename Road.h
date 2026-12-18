#ifndef ROAD_H
#define ROAD_H

class Road {
public:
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

    Road(int to, double distance, int traffic) {
        this->to = to;
        this->distance = distance;
        this->traffic = traffic;
        this->open = true;
        this->next = NULL;
    }

    double getWeight(double modeFactor) {
        return this->distance * (1 + 0.25 * this->traffic * modeFactor);
    }
};

#endif
