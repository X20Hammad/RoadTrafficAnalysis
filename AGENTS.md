# Road Traffic Analysis System - Agent Handoff Guide

## Project overview

This is a beginner-level C++ console project for a Data Structures course. It models a road network as an undirected graph. Intersections are vertices and roads are edges. Each road stores distance, traffic level, and open/closed status.

The project should remain understandable to an Electrical Engineering student in the 3rd semester who has studied basic data structures. Prefer direct loops, simple functions, arrays, pointers, and the project's own data structures. Do not add advanced features just to make the project look more sophisticated.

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
- `Graph.h`: graph operations, intersection and road management, traffic updates, time modes, and map display.
- `Queue.h`: custom array-based circular queue, used by BFS.
- `Stack.h`: custom array-based stack, used by DFS.
- `MinHeap.h`: custom min-heap, used by Dijkstra.
- `FileManager.h`: saves and loads maps in a text file.
- `SampleCity.h`: creates a sample Islamabad/Rawalpindi road network.
- `Routing.h`: Dijkstra, BFS, DFS, route reconstruction, and route display.
- `Analysis.h`: congestion ranking, most-connected intersection, connected components, and network statistics.

All source files are kept in the project root. There should be only one Markdown documentation file: this `AGENTS.md`.

## Data model and important rules

- The graph is undirected. Each road is stored twice: once in each endpoint's adjacency list.
- When changing a road's traffic or open/closed status, keep both copies synchronized.
- Intersection IDs are assigned in insertion order and do not shift after removal. Removed intersections are marked inactive.
- Check `graph.isValid(id)` before using an intersection ID.
- `MAX_NODES` is 100.
- Traffic levels range from 1 (light) to 5 (heavy).
- Closed roads must not be used for routing or connectivity analysis.
- Road cost is `distance * (1 + 0.25 * traffic * modeFactor)`. This is a project-defined score, not a real travel-time estimate.
- The graph uses a custom adjacency list. Do not replace it with STL containers.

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
| 17 | Most-connected intersection (highest open-road count) |
| 18 | Connected components |
| 19 | Network statistics |
| 0 | Exit |

## Module roadmap and status

### Module 1 - Core graph and data structures (complete)

Create the graph using an array of intersection pointers and a custom linked-list adjacency list. Implement adding/removing intersections and roads, plus the custom queue, stack, and min-heap.

### Module 2 - Traffic and persistence (complete)

Add traffic-level updates, random traffic changes, time-of-day modes, map saving/loading, and a sample city.

### Module 3 - Routing (complete)

Add Dijkstra for minimum total weighted road cost, BFS for a route with the fewest roads, and DFS for reachability. These are standard graph algorithms and are retained because routing is a central feature of the project. Their concepts should be explained simply during learning and viva preparation.

### Module 4 - Traffic analysis (complete, simplified in Module 4.1)

Add Top-K congestion ranking, most-connected intersection, connected components, and network statistics. Top-K uses a simple selection sort. Connected components uses BFS and the custom queue. The advanced bridge-detection feature was removed because its low-link DFS technique is beyond the intended course level at this stage.

### Module 4.1 - Cleanup and handoff (current)

Remove unnecessary comments and duplicate Markdown files, keep this handoff guide, simplify the analysis feature set, and make the project easier for a new contributor to understand.

### Module 5 - Incidents and road closures (planned)

Add a simple incident record/log, close and reopen roads, update the network after incidents, and support a basic undo operation. Prefer arrays and the existing stack. Keep the workflow understandable; do not add complex incident prediction.

### Module 6 - Final menu and integration (planned)

Combine the completed features into a clean final menu, validate user input, handle invalid IDs and unavailable routes, and make sure save/load works with the final project.

### Module 7 - Testing and submission preparation (planned)

Test normal and invalid inputs, disconnected networks, closed roads, save/load, routing, and traffic analysis. Prepare the final report, demonstration steps, and viva explanations.

## Difficulty and algorithm guidance

A program cannot perform useful searching, traversal, sorting, or routing without algorithms in the broad sense. However, the project does not need many advanced algorithms.

Keep these ideas at the center:

- Basic linked-list traversal and insertion/deletion.
- Array-based queue and stack operations.
- Simple selection sort for congestion ranking.
- BFS/DFS as standard graph traversal examples.
- Dijkstra is the one more substantial algorithm, retained for weighted route finding.

Do not reintroduce bridge detection / Tarjan low-link logic unless the project owner explicitly requests it and is ready to study it. Avoid AVL trees, advanced shortest-path variants, prediction systems, and unnecessary abstractions.

## Coding rules for future contributors

- Use beginner-readable C++11.
- Do not use STL containers such as `vector`, `list`, `map`, `set`, or `queue`.
- Use the existing custom structures and simple fixed-size arrays where appropriate.
- Keep functions focused and avoid unnecessary classes or templates.
- Follow the existing naming and indentation style.
- Do not add decorative or unnecessary comments. Prefer clear names; add a short comment only when a non-obvious operation genuinely needs it.
- Do not add extra Markdown files. Update this `AGENTS.md` when architecture, module status, build instructions, or menu options change.
- Do not claim a feature is tested unless it has actually been compiled and exercised.
- Before finishing a module, compile with the command above and test the changed feature plus at least one invalid or edge case.
