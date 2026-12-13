# 2. Elementary Graph Operations and Graph Traversals (BFS and DFS)

Covers: "Explain elementary graph operations", "Explain all methods used for traversing a graph with example and write C function", "Develop a C function for DFS, apply to the given graph", "Design the algorithm for BFS and DFS", "Explain BFS and DFS".

---

## 2.1 Elementary graph operations

### Definition
Elementary graph operations are the **basic actions** done on a graph. The two main ones are **traversal** (visit every vertex) and finding **connected components**, supported by simple operations like adding and removing vertices and edges.

### List of operations
| Operation | What it does |
|---|---|
| **Add vertex** | Insert a new vertex into the graph |
| **Add edge** | Join two vertices with an edge |
| **Delete vertex** | Remove a vertex and all edges on it |
| **Delete edge** | Remove one edge |
| **Display vertex** | Print a vertex |
| **Depth first search (DFS)** | Visit vertices going **deep first**, using a stack or recursion |
| **Breadth first search (BFS)** | Visit vertices **level by level**, using a queue |
| **Connected components** | Find the separate connected parts of the graph |
| **Spanning tree** | A tree that connects all vertices using n - 1 edges |

### Points
1. **Traversal** means visiting every vertex **exactly once**.
2. Traversals need a **visited[ ]** array so that no vertex is visited twice.
3. In a **connected** graph, one traversal from any start reaches every vertex.
4. In a **disconnected** graph, one traversal reaches only one component. The traversal is repeated from every unvisited vertex.
5. BFS and DFS can find **connected components** and **spanning trees**.

*In short:* **Add and delete vertices and edges, then traverse with BFS (queue) or DFS (stack).**

---

## 2.2 Depth First Search (DFS)

### Definition
DFS visits a vertex, then moves to **one unvisited neighbour and keeps going deeper** until stuck, then **backtracks** and tries the next neighbour. It works like the preorder traversal of a tree.

### Rules (uses a stack or recursion)
1. **Rule 1:** Visit an unvisited neighbour, mark it visited, display it, and **push** it on the stack.
2. **Rule 2:** If there is no unvisited neighbour, **pop** a vertex from the stack.
3. **Rule 3:** Repeat until the stack is empty.

### Algorithm (recursive)
```
DFS(v):
    mark v as visited
    print v
    for every vertex w adjacent to v
        if w is not visited
            DFS(w)
```

### C function (adjacency matrix)
```c
#define N 7
int adj[N][N];          /* adjacency matrix */
int visited[N];         /* all 0 at the start */

void dfs(int v) {
    int i;
    visited[v] = 1;
    printf("%c ", 'a' + v);
    for (i = 0; i < N; i++)
        if (adj[v][i] && !visited[i])
            dfs(i);
}
```
Time **O(n^2)** with a matrix and **O(n + e)** with adjacency lists. Space **O(n)**.

---

## 2.3 Breadth First Search (BFS)

### Definition
BFS visits the start vertex, then **all its neighbours**, then **all neighbours of those**, and so on, **level by level**. It works like the level order traversal of a tree.

### Rules (uses a queue)
1. **Rule 1:** Visit all unvisited neighbours of the current vertex, mark each visited, display it, and **insert it in the queue**.
2. **Rule 2:** If no unvisited neighbour is left, **remove the front vertex** from the queue and continue from it.
3. **Rule 3:** Repeat until the queue is empty.

### Algorithm
```
BFS(s):
    mark s visited, print s, insert s in queue
    while queue is not empty
        v = remove front of queue
        for every vertex w adjacent to v
            if w is not visited
                mark w visited, print w, insert w in queue
```

### C function (adjacency matrix)
```c
void bfs(int s) {
    int q[N], f = 0, r = 0, i, v;
    for (i = 0; i < N; i++) visited[i] = 0;
    visited[s] = 1; q[r++] = s;
    while (f < r) {
        v = q[f++];
        printf("%c ", 'a' + v);
        for (i = 0; i < N; i++)
            if (adj[v][i] && !visited[i]) { visited[i] = 1; q[r++] = i; }
    }
}
```
Time **O(n^2)** with a matrix and **O(n + e)** with lists. Space **O(n)** for the queue.

---

## 2.4 BFS versus DFS

| BFS | DFS |
|---|---|
| Uses a **queue** | Uses a **stack** (or recursion) |
| Visits **level by level** | Goes **deep** first, then backtracks |
| Like level order of a tree | Like preorder of a tree |
| Finds the **shortest path** (fewest edges) in an unweighted graph | Does not give the shortest path |
| Needs more memory for wide graphs | Needs more memory for deep graphs |
| Used for shortest path, level problems | Used for cycle detection, topological order, components |

---

## 2.5 Worked traversals (verified by program and by hand)

> **Rule used:** when a vertex has several unvisited neighbours, take them in **alphabetical (or increasing number) order**. A different order gives a different but equally valid traversal, so always state this rule in the answer.


## 2.5.1 Example 1: June/July 2025 Q.7(b) and Model Q.07(a)
Undirected graph, edges: **f-b, f-d, b-a, d-a, a-c, a-e, c-g, e-g**.

Adjacency list:
```
 a: b, c, d, e        b: a, f        c: a, g        d: a, f
 e: a, g              f: b, d        g: c, e
```
**DFS starting from c** (asked in June/July 2025):

| Step | Visit | Reason |
|---|---|---|
| 1 | **c** | start |
| 2 | **a** | first unvisited neighbour of c (a, g in order, a first) |
| 3 | **b** | first unvisited neighbour of a |
| 4 | **f** | from b go to f |
| 5 | **d** | from f go to d (b already visited) |
| 6 | back up to a, then **e** | a's next unvisited neighbour |
| 7 | **g** | from e go to g |

**DFS order from c: c, a, b, f, d, e, g**

Also (verified): **DFS from a: a, b, f, d, c, g, e**. **BFS from a: a, b, c, d, e, f, g.**


## 2.5.2 Example 2: June/July 2025 Makeup Q.8(b), BFS from the source vertex a
Undirected graph with vertices a, b, c, d, e and edges **a-b, a-c, a-e, b-d, b-e, c-d, c-e, d-e**.
```
 a: b, c, e      b: a, d, e      c: a, d, e      d: b, c, e      e: a, b, c, d
```
**BFS from a:**

| Step | Queue after the step | Output so far |
|---|---|---|
| start | a | a |
| visit a's neighbours b, c, e | b, c, e | a b c e |
| remove b, add unvisited d | c, e, d | a b c e d |
| remove c, e, d, nothing new | empty | **a b c e d** |

**BFS order: a, b, c, e, d.** For comparison, **DFS from a: a, b, d, c, e.**


## 2.5.3 Example 3: Digraph of June/July 2025 Q.7(a), traversal from 1
Edges 1 to 2, 2 to 3, 2 to 5, 3 to 1, 3 to 4, 5 to 4.
**BFS from 1: 1, 2, 3, 5, 4.** **DFS from 1: 1, 2, 3, 4, 5.** (In a digraph follow the arrows only.)

*In short:* **BFS = queue, level by level. DFS = stack, deep first. Always state the neighbour order you used.**


## 2.6 Connected components and spanning tree (one-line answers)
1. **Connected component:** a maximal set of vertices where every two are joined by a path. Found by calling DFS or BFS from every unvisited vertex, and the number of calls = number of components.
2. **Spanning tree:** a subgraph that is a **tree** and includes **all vertices**. A graph of n vertices gives a spanning tree with **n - 1 edges**. The edges used by a DFS give a **DFS spanning tree**, and by a BFS give a **BFS spanning tree**.
