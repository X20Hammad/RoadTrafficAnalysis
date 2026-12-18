#include <iostream>
#include <string>
#include <limits>
#include "Graph.h"
#include "Queue.h"
#include "Stack.h"
#include "MinHeap.h"
using namespace std;

int readInt(string message, int low, int high) {
    int value;
    while (true) {
        cout << message;
        if (cin >> value && value >= low && value <= high) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter a number from " << low << " to " << high << "." << endl;
    }
}

double readDouble(string message) {
    double value;
    while (true) {
        cout << message;
        if (cin >> value && value > 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter a number greater than 0." << endl;
    }
}

void testDataStructures() {
    Queue q;
    Stack s;
    MinHeap h;
    for (int i = 1; i <= 5; i++) {
        q.enqueue(i * 10);
        s.push(i * 10);
    }
    cout << "Queue (FIFO): ";
    while (!q.isEmpty()) {
        cout << q.dequeue() << " ";
    }
    cout << endl;
    cout << "Stack (LIFO): ";
    while (!s.isEmpty()) {
        cout << s.pop() << " ";
    }
    cout << endl;
    h.push(1, 9.5);
    h.push(2, 3.2);
    h.push(3, 7.0);
    h.push(4, 1.1);
    h.push(5, 5.5);
    cout << "MinHeap (node:key in ascending key order): ";
    int node;
    double key;
    while (h.pop(node, key)) {
        cout << node << ":" << key << " ";
    }
    cout << endl;
}

void loadSampleCity(Graph &g) {
    string names[8] = {"Faisal Chowk", "Blue Area", "Zero Point", "Kashmir Highway", "Saddar", "Faizabad", "Aabpara", "Islamabad Expressway"};
    for (int i = 0; i < 8; i++) {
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
}

int main() {
    Graph g;
    int choice;
    do {
        cout << endl << "===== ROAD TRAFFIC ANALYSIS SYSTEM (Module 1 test) =====" << endl;
        cout << "1. Add intersection" << endl;
        cout << "2. Add road" << endl;
        cout << "3. Remove intersection" << endl;
        cout << "4. Remove road" << endl;
        cout << "5. Display map" << endl;
        cout << "6. Load sample city" << endl;
        cout << "7. Test queue, stack and heap" << endl;
        cout << "0. Exit" << endl;
        choice = readInt("Enter choice: ", 0, 7);

        if (choice == 1) {
            string name;
            cout << "Enter intersection name: ";
            getline(cin, name);
            int id = g.addIntersection(name);
            if (id != -1) {
                cout << "Added with ID " << id << endl;
            }
        }
        else if (choice == 2) {
            if (g.getActiveCount() < 2) {
                cout << "Add at least two intersections first." << endl;
            }
            else {
                int a = readInt("Enter first intersection ID: ", 0, MAX_NODES - 1);
                int b = readInt("Enter second intersection ID: ", 0, MAX_NODES - 1);
                double d = readDouble("Enter distance in km: ");
                int t = readInt("Enter traffic level (1-5): ", 1, 5);
                if (g.addRoad(a, b, d, t)) {
                    cout << "Road added." << endl;
                }
            }
        }
        else if (choice == 3) {
            int id = readInt("Enter intersection ID to remove: ", 0, MAX_NODES - 1);
            if (g.removeIntersection(id)) {
                cout << "Intersection removed." << endl;
            }
        }
        else if (choice == 4) {
            int a = readInt("Enter first intersection ID: ", 0, MAX_NODES - 1);
            int b = readInt("Enter second intersection ID: ", 0, MAX_NODES - 1);
            if (g.removeRoad(a, b)) {
                cout << "Road removed." << endl;
            }
        }
        else if (choice == 5) {
            g.display();
        }
        else if (choice == 6) {
            if (g.getNodeCount() > 0) {
                cout << "Map already has data. Restart the program to load the sample city." << endl;
            }
            else {
                loadSampleCity(g);
                cout << "Sample city loaded." << endl;
            }
        }
        else if (choice == 7) {
            testDataStructures();
        }
    } while (choice != 0);

    cout << "Goodbye." << endl;
    return 0;
}
