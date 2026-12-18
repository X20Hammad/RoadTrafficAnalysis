#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>
#include "Graph.h"

class FileManager {
private:
    static bool readInto(Graph &g, std::string filename, bool showMessages) {
        std::ifstream in(filename.c_str());
        if (!in) {
            if (showMessages) {
                std::cout << "Could not open file: " << filename << std::endl;
            }
            return false;
        }
        std::string header;
        std::getline(in, header);
        if (header != "ROADTRAFFIC_V1") {
            if (showMessages) {
                std::cout << "Not a valid map file." << std::endl;
            }
            return false;
        }
        int n;
        int mode;
        if (!(in >> n >> mode) || n < 0 || n > MAX_NODES) {
            if (showMessages) {
                std::cout << "Map file is corrupted (header values)." << std::endl;
            }
            return false;
        }
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        for (int i = 0; i < n; i++) {
            int active;
            std::string name;
            if (!(in >> active) || (active != 0 && active != 1)) {
                if (showMessages) {
                    std::cout << "Map file is corrupted (intersection " << i << ")." << std::endl;
                }
                return false;
            }
            in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::getline(in, name);
            if (!in || !g.loadNode(name, active == 1)) {
                if (showMessages) {
                    std::cout << "Map file is corrupted (intersection " << i << ")." << std::endl;
                }
                return false;
            }
        }
        int roadTotal;
        int maxRoads = n * (n - 1) / 2;
        if (!(in >> roadTotal) || roadTotal < 0 || roadTotal > maxRoads) {
            if (showMessages) {
                std::cout << "Map file is corrupted (road count)." << std::endl;
            }
            return false;
        }
        for (int i = 0; i < roadTotal; i++) {
            int a;
            int b;
            double distance;
            int traffic;
            int open;
            if (!(in >> a >> b >> distance >> traffic >> open) ||
                (open != 0 && open != 1) ||
                !g.addRoadRaw(a, b, distance, traffic, open == 1)) {
                if (showMessages) {
                    std::cout << "Map file is corrupted (road " << i + 1 << ")." << std::endl;
                }
                return false;
            }
        }
        if (!g.setTimeMode(mode)) {
            if (showMessages) {
                std::cout << "Map file is corrupted (time mode)." << std::endl;
            }
            return false;
        }
        in >> std::ws;
        if (!in.eof()) {
            if (showMessages) {
                std::cout << "Map file contains unexpected data after the final road." << std::endl;
            }
            return false;
        }
        return true;
    }

public:
    static bool save(Graph &g, std::string filename) {
        std::ofstream out(filename.c_str());
        if (!out) {
            std::cout << "Could not create file: " << filename << std::endl;
            return false;
        }
        out << std::setprecision(std::numeric_limits<double>::max_digits10);
        out << "ROADTRAFFIC_V1" << std::endl;
        out << g.getNodeCount() << " " << g.getTimeMode() << std::endl;
        for (int i = 0; i < g.getNodeCount(); i++) {
            Intersection* node = g.getNode(i);
            if (node == NULL) {
                out << 0 << std::endl;
                out << "removed" << std::endl;
            }
            else {
                out << 1 << std::endl;
                out << node->name << std::endl;
            }
        }
        int roadTotal = g.getRoadCount();
        out << roadTotal << std::endl;
        for (int i = 0; i < g.getNodeCount(); i++) {
            Intersection* node = g.getNode(i);
            if (node == NULL) {
                continue;
            }
            Road* current = node->roads.getHead();
            while (current != NULL) {
                if (current->to > i) {
                    out << i << " " << current->to << " " << current->distance << " " << current->traffic << " " << (current->open ? 1 : 0) << std::endl;
                }
                current = current->next;
            }
        }
        out.close();
        if (!out) {
            std::cout << "An error occurred while writing the map file." << std::endl;
            return false;
        }
        return true;
    }

    static bool load(Graph &g, std::string filename) {
        Graph temp;
        if (!readInto(temp, filename, true)) {
            return false;
        }
        g.swap(temp);
        return true;
    }
};

#endif
