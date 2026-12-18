#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
#include <cmath>
#include <sstream>
#include "Graph.h"
#include "Queue.h"
#include "Stack.h"
#include "MinHeap.h"
#include "FileManager.h"
#include "SampleCity.h"
#include "Routing.h"
#include "Analysis.h"
#include "IncidentManager.h"
#include <ctime>
using namespace std;

int readInt(string message, int low, int high) {
    string line;
    while (true) {
        cout << message;
        if (!getline(cin, line)) {
            exit(0);
        }
        stringstream input(line);
        int value;
        char extra;
        if ((input >> value) && !(input >> extra) && value >= low && value <= high) {
            return value;
        }
        cout << "Invalid input. Enter one whole number from " << low << " to " << high << "." << endl;
    }
}

double readDouble(string message) {
    string line;
    while (true) {
        cout << message;
        if (!getline(cin, line)) {
            exit(0);
        }
        stringstream input(line);
        double value;
        char extra;
        if ((input >> value) && !(input >> extra) && value > 0 && isfinite(value)) {
            return value;
        }
        cout << "Invalid input. Enter one finite number greater than 0." << endl;
    }
}

void displayMenu() {
    cout << endl << "===== ROAD TRAFFIC ANALYSIS SYSTEM =====" << endl;
    cout << "--- Road Network ---" << endl;
    cout << "1. Add intersection" << endl;
    cout << "2. Add road" << endl;
    cout << "3. Remove intersection" << endl;
    cout << "4. Remove road" << endl;
    cout << "5. Display map" << endl;
    cout << "6. Load sample city" << endl;
    cout << "24. Find intersection by name" << endl;
    cout << "--- Traffic and Files ---" << endl;
    cout << "8. Update road traffic level" << endl;
    cout << "9. Randomize traffic" << endl;
    cout << "10. Set time of day mode" << endl;
    cout << "11. Save map to file" << endl;
    cout << "12. Load map from file" << endl;
    cout << "--- Routing ---" << endl;
    cout << "13. Dijkstra: lowest traffic-adjusted route" << endl;
    cout << "14. BFS: route with fewest roads" << endl;
    cout << "15. DFS: show reachable intersections" << endl;
    cout << "--- Traffic Analysis ---" << endl;
    cout << "16. Top-K congested roads" << endl;
    cout << "17. Find most-connected intersection" << endl;
    cout << "18. Show connected components" << endl;
    cout << "19. Show network statistics" << endl;
    cout << "--- Incident Management ---" << endl;
    cout << "20. Report incident and close road" << endl;
    cout << "21. Reopen road" << endl;
    cout << "22. Undo last incident action" << endl;
    cout << "23. View incident log" << endl;
    cout << "--- Utilities ---" << endl;
    cout << "7. Test queue, stack and heap" << endl;
    cout << "0. Exit" << endl;
}

void findIntersection(Graph &graph) {
    string name;
    cout << "Enter exact intersection name: ";
    getline(cin, name);
    int id = graph.findByName(name);
    if (id == -1) {
        cout << "Intersection not found." << endl;
        return;
    }

    Intersection* node = graph.getNode(id);
    cout << "Found: " << node->name << " [ID " << id << "]" << endl;
    cout << "Connected roads:" << endl;
    Road* road = node->roads.getHead();
    if (road == NULL) {
        cout << "  No roads connected." << endl;
    }
    while (road != NULL) {
        Intersection* destination = graph.getNode(road->to);
        if (destination != NULL) {
            cout << "  " << destination->name << " [ID " << road->to << "]"
                 << " | " << (road->open ? "OPEN" : "CLOSED")
                 << " | Traffic " << road->traffic << "/5"
                 << " | " << road->distance << " km" << endl;
        }
        road = road->next;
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
    srand(static_cast<unsigned int>(time(0)));
    Graph g;
    IncidentManager incidents;
    int choice;
    do {
        displayMenu();
        choice = readInt("Enter choice: ", 0, 24);

        if (choice == 1) {
            string name;
            cout << "Enter intersection name: ";
            getline(cin, name);
            int id = g.addIntersection(name);
            if (id != -1) {
                incidents.clearHistory();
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
                    incidents.clearHistory();
                    cout << "Road added." << endl;
                }
            }
        }
        else if (choice == 3) {
            int id = readInt("Enter intersection ID to remove: ", 0, MAX_NODES - 1);
            if (g.removeIntersection(id)) {
                incidents.clearHistory();
                cout << "Intersection removed." << endl;
            }
        }
        else if (choice == 4) {
            int a = readInt("Enter first intersection ID: ", 0, MAX_NODES - 1);
            int b = readInt("Enter second intersection ID: ", 0, MAX_NODES - 1);
            if (g.removeRoad(a, b)) {
                incidents.clearHistory();
                cout << "Road removed." << endl;
            }
        }
        else if (choice == 5) {
            g.display();
        }
        else if (choice == 6) {
            if (g.getActiveCount() > 0) {
                cout << "Cannot load the sample city while active intersections exist." << endl;
            }
            else {
                g.clear();
                loadSampleCity(g);
                incidents.clearHistory();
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
                incidents.clearHistory();
                cout << "Map loaded." << endl;
            }
        }
        else if (choice == 13 || choice == 14) {
            int source = readInt("Enter source intersection ID: ", 0, MAX_NODES - 1);
            int destination = readInt("Enter destination intersection ID: ", 0, MAX_NODES - 1);
            RouteResult result;
            bool found;
            if (choice == 13) {
                found = dijkstraRoute(g, source, destination, result);
                if (found) {
                    displayRoute(g, result, "Dijkstra (lowest traffic-adjusted cost)");
                }
                else {
                    cout << "Invalid intersection or no available route." << endl;
                }
            }
            else {
                found = bfsRoute(g, source, destination, result);
                if (found) {
                    displayRoute(g, result, "BFS (fewest roads)");
                }
                else {
                    cout << "Invalid intersection or no available route." << endl;
                }
            }
        }
        else if (choice == 15) {
            int source = readInt("Enter starting intersection ID: ", 0, MAX_NODES - 1);
            int reachable[MAX_NODES];
            int count = dfsReachable(g, source, reachable, MAX_NODES);
            if (count == 0) {
                cout << "Invalid starting intersection." << endl;
            }
            else {
                cout << "DFS reachable intersections (" << count << "):" << endl;
                for (int i = 0; i < count; i++) {
                    Intersection* node = g.getNode(reachable[i]);
                    if (node != NULL) {
                        cout << node->name << " [" << reachable[i] << "]" << endl;
                    }
                }
            }
        }
        else if (choice == 16) {
            if (g.getRoadCount() == 0) {
                cout << "Add roads or load the sample city first." << endl;
            }
            else {
                int k = readInt("How many top congested roads? ", 1, MAX_NODES * (MAX_NODES - 1) / 2);
                showTopCongestedRoads(g, k);
            }
        }
        else if (choice == 17) {
            showMostConnectedIntersection(g);
        }
        else if (choice == 18) {
            showConnectedComponents(g);
        }
        else if (choice == 19) {
            showNetworkStatistics(g);
        }
        else if (choice == 20 || choice == 21) {
            int a = readInt("Enter first intersection ID: ", 0, MAX_NODES - 1);
            int b = readInt("Enter second intersection ID: ", 0, MAX_NODES - 1);
            string description;
            if (choice == 20) {
                cout << "Describe the incident: ";
            }
            else {
                cout << "Reason for reopening (optional): ";
            }
            getline(cin, description);
            if (choice == 20 && description == "") {
                cout << "Incident description cannot be empty." << endl;
            }
            else {
                incidents.changeRoadStatus(g, a, b, choice == 21, description);
            }
        }
        else if (choice == 22) {
            incidents.undoLast(g);
        }
        else if (choice == 23) {
            incidents.showLog(g);
        }
        else if (choice == 24) {
            findIntersection(g);
        }
    } while (choice != 0);

    cout << "Goodbye." << endl;
    return 0;
}
