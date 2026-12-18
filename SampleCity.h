#ifndef SAMPLECITY_H
#define SAMPLECITY_H

#include "Graph.h"

void loadSampleCity(Graph &g) {
    std::string names[12] = {"Faisal Chowk", "Blue Area", "Zero Point", "Kashmir Highway", "Saddar", "Faizabad", "Aabpara", "Islamabad Expressway", "Rawal Chowk", "Peshawar Mor", "Chak Shahzad", "Golra Mor"};
    for (int i = 0; i < 12; i++) {
        g.addIntersection(names[i]);
    }
    g.addRoad(0, 1, 3.5, 2);
    g.addRoad(1, 2, 2.0, 4);
    g.addRoad(2, 3, 4.2, 3);
    g.addRoad(3, 5, 5.0, 5);
    g.addRoad(1, 6, 1.5, 1);
    g.addRoad(6, 4, 3.0, 2);
    g.addRoad(4, 5, 6.5, 3);
    g.addRoad(5, 7, 7.0, 4);
    g.addRoad(0, 4, 8.0, 1);
    g.addRoad(7, 8, 4.5, 2);
    g.addRoad(8, 9, 3.0, 3);
    g.addRoad(9, 10, 5.5, 1);
    g.addRoad(10, 11, 6.0, 2);
    g.addRoad(11, 2, 7.5, 3);
    g.addRoad(9, 5, 4.0, 4);
    g.addRoad(8, 4, 5.0, 2);
}

#endif
