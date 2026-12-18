# Module 3 - Routing Algorithms

This module extends the existing Road Traffic Analysis System (Modules 1 and 2). It reuses the project's custom graph adjacency lists, linked-list roads, queue, stack, and min-heap. No STL graph/container implementation is used.

## New file

- `Routing.h` - route result structure, Dijkstra, BFS, DFS, route reconstruction, and route display functions.

## New menu options

- **13 - Dijkstra:** finds the route with the lowest total traffic-adjusted cost. It uses the custom `MinHeap` and the active time-of-day mode.
- **14 - BFS:** finds a route using the fewest roads (edges). It does not guarantee the shortest physical distance or lowest traffic cost.
- **15 - DFS:** lists every intersection reachable from a selected starting intersection using open roads.

All algorithms ignore closed roads. Invalid intersection IDs and disconnected destinations are handled without accessing invalid nodes.

## Cost calculation

The route cost for each road is obtained from `Graph::getRoadWeight(road)`, which applies the current mode:

`distance * (1 + 0.25 * traffic * modeFactor)`

Dijkstra minimizes the sum of these costs. The displayed physical distance is reported separately in kilometres. The cost is a project-defined routing score, not a time estimate in minutes because the project does not currently define vehicle speed.

## Build and run

Keep all project files in the same directory and compile:

```bash
g++ -std=c++11 -Wall -Wextra main.cpp -o traffic
```

Run on Windows:

```bash
traffic.exe
```

Run on Linux/macOS:

```bash
./traffic
```

Load the sample city using menu option 6, then try options 13-15. Change traffic or time mode first to see Dijkstra's route cost respond to current traffic conditions.

## Complexity

Let V be the number of intersections and E the number of roads.

| Algorithm | Time complexity | Extra space |
|---|---:|---:|
| Dijkstra with binary min-heap | O((V + E) log(V + E)) with duplicate heap entries | O(V + E) |
| BFS | O(V + E) | O(V) |
| Iterative DFS | O(V + E) | O(V) |

## Important distinction for the viva

- Dijkstra chooses the minimum total weighted cost.
- BFS chooses a path with the minimum number of edges when every edge is treated equally.
- DFS explores reachable nodes by going deep before backtracking; it is used here for reachability, not shortest-path calculation.

## Integration note

`main.cpp` is updated with options 13-15. Module 4 onward should preserve these options or merge their menu branches into the final menu. The routing functions are independent of the menu and can be called from other files by including `Routing.h`.
