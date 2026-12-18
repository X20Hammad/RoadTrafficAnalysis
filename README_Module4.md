# Module 4 - Traffic Analysis

This module extends Modules 1-3 with five analysis features.

## Features

1. **Top-K congested roads:** lists the busiest open roads. Roads are ranked by traffic level (1-5), with current traffic-adjusted road cost used as a tie-breaker.
2. **Busiest intersection:** identifies the intersection with the most open connected roads.
3. **Connected components:** uses BFS and the custom queue to show which intersections remain connected through open roads.
4. **Bridge roads / bottlenecks:** uses DFS discovery and low-link values to find roads whose removal would disconnect part of the network.
5. **Network statistics:** displays active intersections, total/open/closed roads, average road distance, average traffic level, and time mode.

## Menu options

- 16: Top-K congested roads
- 17: Busiest intersection
- 18: Connected components
- 19: Bridge roads / bottlenecks
- 20: Network statistics

## Implementation notes

- `Analysis.h` contains the analysis functions.
- The graph remains an undirected adjacency-list graph using the custom linked list.
- Closed roads are ignored for congestion ranking, busiest-intersection degree, connected components, and bridge detection.
- Network statistics include closed roads in total road count and average distance/traffic, while also reporting the closed-road count separately.
- Top-K ranking uses selection sort, so its sorting cost is O(E^2). Connected components, bridge detection, busiest intersection, and statistics take O(V + E).
- No STL containers are used.

## Build

```bash
g++ -std=c++11 -Wall -Wextra main.cpp -o traffic
```
