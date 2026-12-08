# City Road Connectivity Graph

A console-based C program that represents a road network between cities as an undirected graph using an adjacency list, with BFS and DFS route traversals.

## Features

- Configure up to 20 cities (`MAX = 20`) at runtime with names up to 49 characters.
- Add undirected roads (`src <-> dest`) between distinct cities.
- Display the adjacency list for every city in the network.
- Run **BFS** (queue-based level traversal) and **DFS** (recursive depth traversal) from any starting city.
- Free all heap-allocated linked-list nodes before program exit.

## Project Structure

```text
.
├── road_graph.c   # Graph implementation, BFS/DFS, and CLI menu
└── README.md      # Project documentation
```

## Build and Run

Requires a C compiler (such as `gcc`):

```bash
gcc -Wall -Wextra -o road_graph road_graph.c
./road_graph
```

## Example Session

```text
Enter number of cities (Max 20): 3
Enter city 1 name: Jaipur
Enter city 2 name: Delhi
Enter city 3 name: Agra

1. Add Road
2. Display
3. BFS
4. DFS
5. Exit
Choice: 1
Source and destination (1-3): 1 2
Road added!

Choice: 2

--- ROAD CONNECTIVITY ---
Jaipur -> Delhi -> NULL
Delhi -> Jaipur -> NULL
Agra -> NULL

Choice: 3
Start city (1-3): 1
BFS Route: Jaipur Delhi
```

## Complexity

- **Time Complexity:** `O(V + E)` for BFS and DFS, where `V` is the number of cities and `E` is the number of roads.
- **Space Complexity:** `O(V + E)` for the adjacency list, visited array, queue, and recursion stack.

## Limitations

- City count is capped at `20` and city names at `49` characters.
- Non-integer input at the menu prompt can cause repeated loop prompts due to `scanf`.

## Author

**Krishna Yadav**
