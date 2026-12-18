#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <iostream>
#include <fstream>
#include <string>
#include "Graph.h"
using namespace std;

class FileManager {
private:
    static bool readInto(Graph &g, string filename, bool showMessages) {
        ifstream in(filename.c_str());
        if (!in) {
            if (showMessages) {
                cout << "Could not open file: " << filename << endl;
            }
            return false;
        }
        string header;
        getline(in, header);
        if (header != "ROADTRAFFIC_V1") {
            if (showMessages) {
                cout << "Not a valid map file." << endl;
            }
            return false;
        }
        int n;
        int mode;
        if (!(in >> n >> mode) || n < 0 || n > MAX_NODES) {
            if (showMessages) {
                cout << "Map file is corrupted (header values)." << endl;
            }
            return false;
        }
        in.ignore(1000, '\n');
        for (int i = 0; i < n; i++) {
            int active;
            string name;
            if (!(in >> active) || (active != 0 && active != 1)) {
                if (showMessages) {
                    cout << "Map file is corrupted (intersection " << i << ")." << endl;
                }
                return false;
            }
            in.ignore(1000, '\n');
            getline(in, name);
            if (!in || !g.loadNode(name, active == 1)) {
                if (showMessages) {
                    cout << "Map file is corrupted (intersection " << i << ")." << endl;
                }
                return false;
            }
        }
        int roadTotal;
        if (!(in >> roadTotal) || roadTotal < 0) {
            if (showMessages) {
                cout << "Map file is corrupted (road count)." << endl;
            }
            return false;
        }
        for (int i = 0; i < roadTotal; i++) {
            int a;
            int b;
            double distance;
            int traffic;
            int open;
            if (!(in >> a >> b >> distance >> traffic >> open) || !g.addRoadRaw(a, b, distance, traffic, open == 1)) {
                if (showMessages) {
                    cout << "Map file is corrupted (road " << i + 1 << ")." << endl;
                }
                return false;
            }
        }
        if (!g.setTimeMode(mode)) {
            if (showMessages) {
                cout << "Map file is corrupted (time mode)." << endl;
            }
            return false;
        }
        return true;
    }

public:
    static bool save(Graph &g, string filename) {
        ofstream out(filename.c_str());
        if (!out) {
            cout << "Could not create file: " << filename << endl;
            return false;
        }
        out << "ROADTRAFFIC_V1" << endl;
        out << g.getNodeCount() << " " << g.getTimeMode() << endl;
        for (int i = 0; i < g.getNodeCount(); i++) {
            Intersection* node = g.getNode(i);
            if (node == NULL) {
                out << 0 << endl;
                out << "removed" << endl;
            }
            else {
                out << 1 << endl;
                out << node->name << endl;
            }
        }
        int roadTotal = g.getRoadCount();
        out << roadTotal << endl;
        for (int i = 0; i < g.getNodeCount(); i++) {
            Intersection* node = g.getNode(i);
            if (node == NULL) {
                continue;
            }
            Road* current = node->roads.getHead();
            while (current != NULL) {
                if (current->to > i) {
                    out << i << " " << current->to << " " << current->distance << " " << current->traffic << " " << (current->open ? 1 : 0) << endl;
                }
                current = current->next;
            }
        }
        out.close();
        return true;
    }

    static bool load(Graph &g, string filename) {
        Graph temp;
        if (!readInto(temp, filename, true)) {
            return false;
        }
        g.clear();
        readInto(g, filename, false);
        return true;
    }
};

#endif
