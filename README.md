# Road Traffic Analysis System

Data Structures Lab - Complex Engineering Activity (Project 6)
Air University, Islamabad

A C++ console application that models a city as a weighted graph. Intersections are nodes and roads are weighted edges (distance and traffic level). Later modules add routing and traffic analysis on top of this model.

## Build and run

    g++ main.cpp -o traffic
    ./traffic

All code is header-only, so only main.cpp needs to be compiled. Keep all files in one folder.

## Module status

| Module | Description | Status |
|--------|-------------|--------|
| 1 | Core graph, linked list, queue, stack, min-heap | Done |
| 2 | Traffic updates, time-of-day modes, random traffic, file save/load | Done |
| 3 | Routing: Dijkstra, BFS, DFS | Done |
| 4 | Traffic analysis: congestion ranking, bottlenecks, components, network statistics | Done |
| 5 | Road closures, incident log, undo | Pending |
| 6 | Final menu and integration | Pending |
| 7 | Testing, report, viva | Pending |

## Files

| File | Purpose |
|------|---------|
| Road.h | One road (linked list node): destination, distance, traffic level, open/closed flag |
| RoadList.h | Custom singly linked list used as each intersection's adjacency list |
| Intersection.h | One intersection: ID, name, active flag, its road list |
| Queue.h | Circular array queue of ints (for BFS) |
| Stack.h | Array stack of ints (for DFS and undo) |
| MinHeap.h | Min-heap of (node, key) pairs (priority queue for Dijkstra) |
| Graph.h | The map: add/remove intersections and roads, traffic updates, time modes, display |
| FileManager.h | Save and load the map to a text file |
| SampleCity.h | Preloaded sample city (12 intersections, 16 roads) |
| Routing.h | Dijkstra, BFS, DFS, route reconstruction and display |
| Analysis.h | Top-K congestion, busiest intersection, connected components, bridge detection, network statistics |
| main.cpp | Test menu (will be replaced by the full menu in Module 6) |

## How the graph works

- The graph uses adjacency lists built from our own linked list (no STL containers).
- Roads are undirected. Each road is stored twice, once per end, and Graph keeps both copies in sync.
- Removing an intersection marks it inactive and deletes its roads. IDs never shift. Always check `isValid(id)` before using an ID.
- Maximum 100 intersections (MAX_NODES).

## Road cost

    cost = distance x (1 + 0.25 x traffic x modeFactor)

Traffic level is 1 (light) to 5 (heavy). The mode factor depends on the time of day:

| Mode | Factor |
|------|--------|
| 1 Night | 0.5 |
| 2 Normal (default) | 1.0 |
| 3 Morning Rush | 1.5 |
| 4 Evening Rush | 1.8 |

Routing algorithms get road cost from `Graph::getRoadWeight(Road*)` so that the current mode is applied, and skip roads where `open` is false. Dijkstra minimizes this cost; BFS minimizes the number of roads.

## Save file format

Plain text, one value per line unless shown:

    ROADTRAFFIC_V1
    <number of nodes> <time mode>
    <1 or 0 for active>          (repeated per node, followed by the name on the next line)
    <name>
    <number of roads>
    <a> <b> <distance> <traffic> <open 1/0>     (one line per road)

Loading checks the whole file first. If the file is missing or corrupted, the current map is left untouched.

## Data structures used

| Structure | Where |
|-----------|-------|
| Graph (adjacency list) | Graph.h |
| Linked list | RoadList.h |
| Queue | Queue.h, BFS |
| Stack | Stack.h, DFS and undo |
| Min-heap | MinHeap.h, Dijkstra |

## Complexity

| Operation | Time |
|-----------|------|
| Add intersection | O(V) (duplicate name check) |
| Add road | O(deg) |
| Remove road | O(deg) |
| Remove intersection | O(V + E) |
| Heap push / pop | O(log n) |
| Queue / stack operations | O(1) |
| Dijkstra (binary min-heap) | O((V + E) log(V + E)) with duplicate heap entries |
| BFS / DFS | O(V + E) |
| Randomize traffic | O(V + E) |
| Connected components | O(V + E) |
| Bridge-road detection | O(V + E) |
| Busiest intersection | O(V + E) |
| Top-K congestion sorting | O(E²) (selection sort) |
| Network statistics | O(V + E) |

## Module 4: traffic analysis

- **Top-K congested roads:** collects each undirected open road once, then sorts by traffic level (highest first); road cost breaks ties.
- **Busiest intersection:** finds the active intersection with the greatest number of open roads.
- **Connected components:** uses BFS and the custom queue to list groups connected through open roads.
- **Bridge roads:** uses DFS discovery and low-link values to find open roads whose removal would split a connected component.
- **Network statistics:** reports active intersections, total/open/closed roads, average distance, average traffic level, and current time mode.

All network analysis treats closed roads as unavailable for connectivity. Network statistics still include closed roads in total road count and averages, and report them separately. Congestion ranking includes open roads only.

## Test menu (current main.cpp)

1 add intersection, 2 add road, 3 remove intersection, 4 remove road, 5 display map, 6 load sample city, 7 test queue/stack/heap, 8 update traffic, 9 randomize traffic, 10 set time mode, 11 save map, 12 load map, 13 Dijkstra, 14 BFS, 15 DFS, 16 top-K congested roads, 17 busiest intersection, 18 connected components, 19 bridge roads, 20 network statistics.

## Team

| Member | Modules |
|--------|---------|
| (name) | (modules) |
| (name) | (modules) |
| (name) | (modules) |
