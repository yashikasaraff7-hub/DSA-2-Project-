# Benchmark procedure
1. Compile the C++ project with the same compiler and flags for every run:
   `g++ -std=c++17 -O2 -Wall -Wextra src/main.cpp -o airport_checker`
2. Use the same machine and generate directed graphs at the sizes listed in benchmark_template.csv.
3. Keep graph generation outside the timed section.
4. For each graph, time one BFS query, one DFS query, and the full Warshall preprocessing separately.
5. Repeat each measurement at least 5 times and record the median.
6. Check that BFS, DFS, and the Warshall matrix agree on the tested source/destination pairs.
7. Fill the blank columns in benchmark_template.csv. Do not invent timings.

For a fair workload comparison, also calculate total estimated work for Q queries:
- Repeated traversal: approximately Q × O(V + E)
- Preprocessing: O(V^3) + Q × O(1) closure lookups
