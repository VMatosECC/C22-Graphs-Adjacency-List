# Graph: Adjacency List with BFS and DFS

A small C++ class that stores an **undirected graph** as an adjacency list and traverses it with
**breadth-first search (BFS)** and **depth-first search (DFS)**. Written for a CS2 data structures course.

---

## Files

| File | Contents |
|---|---|
| `Graph.h` | The `Graph` class (header only) |
| `main.cpp` | Test program: builds a 6-vertex graph and runs every operation |

---

## Build and run

```bash
g++ -std=c++17 -Wall -Wextra main.cpp -o graph
./graph
```

Any C++17 compiler works, including Visual Studio and Xcode. Add both files to the project and run.

---

## How the graph is stored

```cpp
vector< list<int> > neighbors;   // neighbors[v] = vertices adjacent to v
vector<bool>        discovered;  // discovered[v] = true once a traversal reaches v
vector<int>         parent;      // parent[v] = vertex that discovered v (-1 = none)
```

- Vertices are numbered `0` to `size() - 1`, and the number is the index into each vector.
- `neighbors[v]` holds the vertices adjacent to `v`. Because the graph is undirected,
  each edge `(v, w)` appears twice: `w` in `neighbors[v]` and `v` in `neighbors[w]`.
- Memory use is O(V + E), where V is the number of vertices and E the number of edges.

---

## Public interface

| Function | What it does |
|---|---|
| `int addVertex()` | Adds a vertex and returns its number (0, 1, 2, ...) |
| `void addEdge(int v1, int v2)` | Adds the undirected edge v1–v2. Ignores duplicates and self-loops |
| `bool hasEdge(int v, int w) const` | `true` if v and w are adjacent |
| `int size() const` | Number of vertices |
| `void showGraphComponents() const` | Prints each vertex and its neighbor list |
| `int bfs(int v)` | BFS from v. Prints the tree edges and returns the number of vertices discovered |
| `void dfs(int v)` | DFS from v (recursive). Prints the tree edges |
| `int parentOf(int v) const` | The vertex that discovered v in the last traversal, or -1 |

A vertex number outside `0 .. size()-1` throws `std::out_of_range`.

---

## Example

`main.cpp` builds this graph:

```
        0
        |
        1
      / | \
     2  3  4
      \ |  /
        5
```

```cpp
Graph g1;
for (int i = 0; i < 6; i++)
    g1.addVertex();

g1.addEdge(0, 1);  g1.addEdge(1, 2);  g1.addEdge(1, 3);  g1.addEdge(1, 4);
g1.addEdge(4, 5);  g1.addEdge(2, 5);  g1.addEdge(3, 5);

g1.dfs(0);
g1.bfs(0);
```

Output (tree edges, `[parent,child]`):

```
 Traverse Graph Applying DFS
 [0,1] [1,2] [2,5] [5,4] [5,3]

 Traverse Graph Applying BFS
 [0,1] [1,2] [1,3] [1,4] [2,5]

 BFS discovered 6 of 6 vertices: the graph is connected
```

- **DFS goes deep:** 0 → 1 → 2 → 5 → 4, then backs up to reach 3.
- **BFS goes wide:** it discovers all of 1's neighbors (2, 3, 4) before moving on to 5.
- Neighbors are visited in the order the edges were added, so changing the order of
  the `addEdge` calls changes the traversal output.

---

## Using the traversals

| Task | How |
|---|---|
| Is the graph connected? | `g.bfs(0) == g.size()` |
| BFS spanning tree | Follow `parentOf(v)` from any vertex back to the start |
| Shortest path (fewest edges) from the start to v | The same parent chain, read in reverse |
| Does the graph have a cycle? | During BFS, an edge (u, w) where w is already discovered and is not u's parent closes a cycle |
| Is the graph bipartite? | Color BFS levels alternately; an edge between two same-colored vertices means it is not |

---

## Complexity

| Operation | Time |
|---|---|
| `addVertex` | O(1) |
| `addEdge`, `hasEdge` | O(deg(v)) |
| `bfs`, `dfs` | O(V + E) |

---

## Exercises

1. Add `bool isConnected()` using `bfs`.
2. Add `vector<int> shortestPath(int from, int to)` using the `parent` vector.
3. Add `bool hasCycle()` using the "discovered but not the parent" rule.
4. Count the connected components by running BFS from every undiscovered vertex.
5. Replace `list<int>` with `vector<int>`. What changes, and what stays the same?
