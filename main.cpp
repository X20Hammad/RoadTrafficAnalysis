#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
#include "Graph.h"
#include "Queue.h"
#include "Stack.h"
#include "MinHeap.h"
#include "FileManager.h"
#include "SampleCity.h"
#include <ctime>
using namespace std;

int readInt(string message, int low, int high) {
    int value;
    while (true) {
        cout << message;
        if (cin >> value && value >= low && value <= high) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof()) {
            exit(0);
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
        if (cin.eof()) {
            exit(0);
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

int main() {
    srand(time(0));
    Graph g;
    int choice;
    do {
        cout << endl << "===== ROAD TRAFFIC ANALYSIS SYSTEM (Modules 1-2 test) =====" << endl;
        cout << "1. Add intersection" << endl;
        cout << "2. Add road" << endl;
        cout << "3. Remove intersection" << endl;
        cout << "4. Remove road" << endl;
        cout << "5. Display map" << endl;
        cout << "6. Load sample city" << endl;
        cout << "7. Test queue, stack and heap" << endl;
        cout << "8. Update road traffic level" << endl;
        cout << "9. Randomize traffic" << endl;
        cout << "10. Set time of day mode" << endl;
        cout << "11. Save map to file" << endl;
        cout << "12. Load map from file" << endl;
        cout << "0. Exit" << endl;
        choice = readInt("Enter choice: ", 0, 12);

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
        else if (choice == 8) {
            int a = readInt("Enter first intersection ID: ", 0, MAX_NODES - 1);
            int b = readInt("Enter second intersection ID: ", 0, MAX_NODES - 1);
            int t = readInt("Enter new traffic level (1-5): ", 1, 5);
            if (g.setTraffic(a, b, t)) {
                cout << "Traffic updated." << endl;
            }
        }
        else if (choice == 9) {
            g.randomizeTraffic();
            cout << "Traffic randomized on all roads." << endl;
        }
        else if (choice == 10) {
            cout << "1. Night  2. Normal  3. Morning Rush  4. Evening Rush" << endl;
            int m = readInt("Select mode: ", 1, 4);
            g.setTimeMode(m);
            cout << "Mode set to " << g.getModeName() << endl;
        }
        else if (choice == 11) {
            string filename;
            cout << "Enter file name (e.g. map.txt): ";
            getline(cin, filename);
            if (filename == "") {
                cout << "File name cannot be empty." << endl;
            }
            else if (FileManager::save(g, filename)) {
                cout << "Map saved." << endl;
            }
        }
        else if (choice == 12) {
            string filename;
            cout << "Enter file name to load: ";
            getline(cin, filename);
            if (FileManager::load(g, filename)) {
                cout << "Map loaded." << endl;
            }
        }
    } while (choice != 0);

    cout << "Goodbye." << endl;
    return 0;
}
