# Road Traffic Analysis System - Agent Handoff Guide

## Project overview

This is a beginner-friendly C++ console project for a Data Structures course. It models an undirected road network as a graph. Intersections are vertices and roads are edges. Each road stores its destination, distance, traffic level, and open/closed status.

The intended level is an Electrical Engineering student in the 3rd semester who has studied data structures and algorithms up to the topics before graphs. Graph algorithms such as BFS, DFS, and Dijkstra are included in this project, but future contributors must explain unfamiliar graph concepts from scratch. Keep code direct and avoid advanced techniques that are not needed for the requirements.

## Build and run

Compile from the project folder:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o traffic
```

On Windows, run `traffic.exe`. On Linux/macOS, run `./traffic`.

Load the sample city with menu option 6.

## Project files

- `main.cpp`: console menu, input validation, and calls to project functions.
- `Road.h`: one road record; stores destination ID, distance, traffic level, open/closed status, and next pointer.
- `RoadList.h`: custom singly linked list of roads.
- `Intersection.h`: one intersection and its adjacency list.
- `Graph.h`: graph operations, intersection and road management, traffic updates, time modes, road status changes, map display, and graph swapping for safe file loads.
- `Queue.h`: custom array-based circular queue, used by BFS and connected-components analysis.
- `Stack.h`: custom array-based stack, used by DFS and incident undo history.
- `MinHeap.h`: custom min-heap, used by Dijkstra.
- `FileManager.h`: saves and loads maps in a text file, including road status; validates a temporary graph before replacing the current map.
- `SampleCity.h`: creates a sample Islamabad/Rawalpindi road network.
- `Routing.h`: Dijkstra, BFS, DFS, route reconstruction, and route display.
- `Analysis.h`: congestion ranking, most-connected intersection, connected components, and network statistics.
- `IncidentManager.h`: incident records, road closure/reopening, incident log, and undo of the latest incident actions.

All source files are kept in the project root. Keep `AGENTS.md` as the only Markdown documentation file; update it after every module.

## Data model and important rules

- The graph is undirected. Each road is stored twice: once in each endpoint's adjacency list.
- When changing a road's traffic or open/closed status, keep both copies synchronized using the Graph class functions.
- Intersection IDs are assigned in insertion order and do not shift after removal. Removed intersections are marked inactive.
- Check `graph.isValid(id)` before using an intersection ID.
- `MAX_NODES` is 100.
- Traffic levels range from 1 (light) to 5 (heavy).
- Closed roads must not be used for routing or connectivity analysis.
- Road cost is `distance * (1 + 0.25 * traffic * modeFactor)`. This is a project-defined score, not a real travel-time estimate.
- The graph uses a custom adjacency list. Do not replace it with STL containers.
- Incident history holds up to 200 actions in memory. The incident log and undo history are not saved to disk. The road's open/closed status is saved with the map.
- Undo is LIFO: it reverses the most recent incident action first. Topology changes (adding/removing intersections or roads, or loading a map) clear the undo history to prevent stale actions from changing unrelated roads.

## Current menu

| Option | Function |
|---:|---|
| 1 | Add intersection |
| 2 | Add road |
| 3 | Remove intersection |
| 4 | Remove road |
| 5 | Display map |
| 6 | Load sample city |
| 7 | Test queue, stack, and min-heap |
| 8 | Update road traffic |
| 9 | Randomize traffic |
| 10 | Set time-of-day mode |
| 11 | Save map |
| 12 | Load map |
| 13 | Dijkstra route (lowest traffic-adjusted cost) |
| 14 | BFS route (fewest roads) |
| 15 | DFS reachable intersections |
| 16 | Top-K congested roads |
| 17 | Most-connected intersection |
| 18 | Connected components |
| 19 | Network statistics |
| 20 | Report an incident and close a road |
| 21 | Reopen a road |
| 22 | Undo the latest incident action |
| 23 | View incident log |
| 24 | Find intersection by exact name and display its connected roads |
| 0 | Exit |

## Module roadmap and status

### Module 1 - Core graph and data structures (complete)

Created the graph using an array of intersection pointers and a custom linked-list adjacency list. Added intersection and road insertion/removal, plus custom queue, stack, and min-heap structures.

### Module 2 - Traffic and persistence (complete)

Added traffic-level updates, random traffic changes, time-of-day modes, map saving/loading, and the sample city.

### Module 3 - Routing (complete)

Added Dijkstra for minimum total weighted road cost, BFS for a route with the fewest roads, and DFS for reachability. These are standard graph algorithms and should be explained from scratch when teaching or preparing the viva.

### Module 4 - Traffic analysis (complete)

Added Top-K congestion ranking using selection sort, most-connected intersection, connected components using BFS, and network statistics. Advanced bridge detection was removed to keep the project at the intended course level.

### Module 4.1 - Cleanup and handoff (complete)

Removed unnecessary comments and duplicate Markdown documentation, simplified the analysis feature set, and created this handoff guide.

### Module 5 - Incident management and road closures (complete)

Added `Graph::setRoadStatus()` to change the open/closed state of both copies of an undirected road. Added `IncidentManager.h` with a fixed-size incident log, road closure and reopening records, and undo using the existing custom stack. Added menu options 20-23. A road's open/closed state remains part of the normal map save file. Incident descriptions and undo history are currently session-only and are cleared when the road network topology changes or a new map is loaded.

### Module 6 - Final menu and integration (complete)

Organized the console menu into clear groups for road network management, traffic and files, routing, analysis, incident management, and utilities. Added option 24 to find an intersection by its exact name and display its connected roads, status, traffic level, and distance. Improved positive-number input validation so non-finite values such as infinity are rejected. Kept the existing modules and data structures integrated without adding advanced algorithms or STL containers.

### Module 7 - Final audit, testing, and hardening (complete)

Performed a senior-style code review and hardened the existing application without adding new features or changing the intended course level.

- Disabled unsafe copying for classes that own dynamic memory (`Graph`, `RoadList`, `Queue`, `Stack`, `MinHeap`, and `Road`). `Intersection` is consequently non-copyable through its `RoadList` member.
- Added `Graph::swap()` and changed map loading to parse once into a temporary graph, then swap only after complete validation. A failed load leaves the current graph unchanged.
- Tightened map validation: road counts cannot exceed the graph's maximum possible edges, road status must be exactly 0 or 1, and unexpected trailing data is rejected.
- Map saves now use `max_digits10` precision so double distances survive a save/load round trip without avoidable precision loss. Write failures are checked after closing the file.
- Graph road insertion rejects NaN, infinity, and distances large enough to overflow a maximum-length traffic-adjusted route.
- Console numeric input is line-based and rejects trailing junk such as `3abc` or `4.5km`.
- Removed `using namespace std` from headers to avoid leaking namespace names into files that include them.
- Loading the sample city after all intersections have been removed now clears inactive ID history first, preventing the sample loader from trying to create roads using stale IDs.
- Corrected the Dijkstra menu/result wording: it finds the lowest traffic-adjusted project cost, not a real-world fastest travel time.
- Top-K analysis now rejects non-positive requests when called directly.

Testing performed:

- Built with `g++ -std=c++11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow main.cpp -o traffic` with no warnings.
- Built and ran the application and a separate audit test harness with AddressSanitizer and UndefinedBehaviorSanitizer.
- Exercised queue wraparound/growth, stack growth, heap ordering/growth, graph capacity, duplicate/self roads, invalid and non-finite distances, intersection deletion, Dijkstra/BFS/DFS, closed-road routing, incident undo, valid map round trips, malformed map rejection, precision preservation, and failed-load preservation of the existing graph.
- Exercised the menu flow across network editing, traffic updates, time modes, routing, analysis, incidents, save/load, data-structure demonstration, and exit.
- Verified that removing all active intersections and then loading the sample city produces 12 intersections and 16 roads.

No report or viva material was added in this module.

## Difficulty and algorithm guidance

A program cannot perform useful searching, traversal, sorting, or routing without algorithms in the broad sense. The goal is to use algorithms appropriate to the course and explain them clearly.

- Basic linked-list traversal and insertion/deletion.
- Array-based queue and stack operations.
- Simple selection sort for congestion ranking.
- BFS/DFS as graph traversal examples.
- Dijkstra for weighted route finding; explain it from scratch because it may not have been covered in the student's course yet.
- Incident undo uses the stack's LIFO behavior; no new graph algorithm is needed for Module 5.

Do not reintroduce bridge detection / Tarjan low-link logic unless explicitly requested. Avoid Kruskal, AVL trees, advanced shortest-path variants, prediction systems, and unnecessary abstractions unless a future requirement genuinely needs them.

## Module 6 integration notes

- Menu options are grouped by purpose; option numbers remain stable for existing features.
- Option 24 uses the existing linear `Graph::findByName()` search and then traverses that intersection's adjacency list.
- `readDouble()` accepts only positive finite values.
- The project remains a console application and uses the existing custom data structures.

## Coding rules for future contributors

- Use beginner-readable C++11.
- Do not use STL containers such as `vector`, `list`, `map`, `set`, or `queue`.
- Use the existing custom structures and simple fixed-size arrays where appropriate.
- Keep functions focused and avoid unnecessary classes or templates.
- Follow the existing naming and indentation style.
- Do not add decorative or unnecessary comments. Prefer clear names; add a short comment only when a non-obvious operation genuinely needs it.
- Do not add extra Markdown files. Update this `AGENTS.md` whenever architecture, module status, build instructions, or menu options change.
- Do not claim a feature is tested unless it has actually been compiled and exercised.
- Before finishing a module, compile with the command above and test the changed feature plus at least one invalid or edge case.
