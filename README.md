# Airport Connection Feasibility Checker
**Case Study 58 — Graph Reachability & Transitive Closure**

## What this project does
The program models airports as vertices and direct flights as directed edges. It checks whether a destination airport can be reached from a source airport using zero or more flight connections.

This is a reachability checker. It does **not** calculate ticket prices, flight schedules, shortest travel time, or cheapest routes.

## Algorithms
1. **BFS (Breadth-First Search):** uses a queue and explores reachable airports level by level.
2. **DFS (Depth-First Search):** uses an explicit stack and explores one branch before backtracking.
3. **Warshall's algorithm:** computes all-pairs reachability using a Boolean matrix.

## Requirements
- C++ compiler supporting C++11 or later (C++17 recommended).
- No external libraries are required.

## Compile and run
From the project root:

```bash
g++ -std=c++17 -O2 -Wall -Wextra src/main.cpp -o airport_checker
./airport_checker
```
On Windows:
```bash
g++ -std=c++17 -O2 -Wall -Wextra src/main.cpp -o airport_checker.exe
airport_checker.exe
```

## Quick demonstration
1. Run the program.
2. Select `6` to load the sample network:
   - Mumbai -> Delhi
   - Delhi -> Bengaluru
   - Bengaluru -> Chennai
   - Kolkata -> Mumbai
3. Select `4`, enter `Mumbai` and `Chennai`: both BFS and DFS should say `REACHABLE`.
4. Try `Chennai` and `Kolkata`: both should say `NOT REACHABLE`.
5. Select `5` to display the transitive-closure matrix.

## Complexity
Let V be the number of airports and E the number of direct flights.

| Method | Time | Auxiliary space | Use |
|---|---:|---:|---|
| BFS query | O(V + E) | O(V) | Individual reachability query |
| DFS query | O(V + E) | O(V) | Individual reachability query |
| Warshall preprocessing | O(V^3) | O(V^2) | All-pairs reachability |
| Closure lookup after preprocessing | O(1) | O(1) per lookup | Many repeated queries |

## Assumptions and limitations
- Flights are directed: A -> B does not imply B -> A.
- Duplicate direct edges are ignored.
- Airport names are case-sensitive and must be entered exactly as listed.
- The closure matrix sets `reach[i][i] = true`, treating an airport as reachable from itself using a zero-flight journey. This is the standard reflexive reachability convention.
- The model treats each listed direct flight as available; it ignores dates, times, capacity, cancellations, costs, and real-world operational constraints.
- The current menu lets the user add airports and direct flights during a run. Data is not saved after the program exits.

## Testing
See `tests/test_cases.csv` for hand-checkable cases. Use the demo network to verify the main examples. For full benchmarking, run the provided benchmark procedure in the report using the same compiler, machine, and optimization settings for all methods.

## Files
- `src/main.cpp` — complete C++ implementation.
- `tests/test_cases.csv` — suggested validation cases and expected outcomes.
- `docs/algorithm_design_and_report.docx` — editable report.
- `docs/4_slide_presentation.pptx` — presentation.
- `benchmark/benchmark_template.csv` — record measured results here.
