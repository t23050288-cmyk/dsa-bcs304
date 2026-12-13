# 1. Graphs: Abstract Data Type, Terminology and Representation

Covers: "Define graph, explain graph ADT", "Define digraph, weighted graph, self loop, parallel edges, connected graph, vertex", "Adjacency matrix and adjacency list of the given graph", "Compare a graph with a tree".

---

## 1.1 Graph

### Definition
A **graph G = (V, E)** is a set **V of vertices (nodes)** together with a set **E of edges** that join pairs of vertices.

### Points
1. A vertex stores information. An edge shows a **relation** between two vertices.
2. **Undirected graph:** an edge (u, v) is the same as (v, u), a two-way link.
3. **Directed graph (digraph):** an edge <u, v> goes **from u to v only**, shown with an arrow.
4. A graph with **n** vertices and no repeated edges has at most **n(n-1)/2** edges (undirected) or **n(n-1)** edges (directed).
5. Used for road maps, networks, social media, and scheduling.

### Diagram
```
  Undirected              Directed
   a ---- b                a ---> b
   |      |                ^      |
   c ---- d                |      v
                           c <--- d
 V = {a,b,c,d}            E = <a,b> <b,d> <d,c> <c,a>
 E = {ab, ac, bd, cd}
```

*In short:* **Graph = vertices + edges. Undirected has lines, directed has arrows.**

---

## 1.2 Graph terminology (learn these, they come as 4-mark questions)

| Term | Meaning | Example |
|---|---|---|
| **Vertex (node)** | A point of the graph | a, b, c |
| **Edge** | A link between two vertices | (a, b) |
| **Digraph (directed graph)** | Every edge has a direction, drawn as an arrow | a -> b |
| **Weighted graph** | Every edge carries a number (cost, distance) | a --5-- b |
| **Self loop** | An edge that starts and ends at the **same vertex** | d -> d |
| **Parallel edges (multi-edges)** | **Two or more edges** between the same pair of vertices | two lines a to b |
| **Adjacent vertices** | Two vertices joined by an edge | a and b |
| **Incident** | An edge is incident on the two vertices it joins | edge ab on a, b |
| **Degree of a vertex** | Number of edges on it. In a digraph: **in-degree** (arrows in) and **out-degree** (arrows out) | |
| **Path** | A sequence of vertices joined by edges | a, b, d |
| **Cycle** | A path that starts and ends at the same vertex | a, b, d, c, a |
| **Connected graph** | There is a **path between every pair** of vertices | |
| **Complete graph** | Every pair of vertices is joined by an edge | |
| **Subgraph** | A graph made from some vertices and edges of another | |

### Diagram of the four most asked terms
```
 Self loop        Parallel edges       Weighted           Digraph
    (D)@            A ======= B       A --4-- B         A ----> B
```
*In short:* **Loop = edge to itself. Parallel = two edges, same pair. Weighted = numbers on edges. Digraph = arrows.**

---

## 1.3 Graph ADT (abstract data type)

### Definition
The **Graph ADT** lists the **objects** (a set of vertices and edges) and the **operations** allowed on them, without saying how they are stored.

### Operations of the ADT
| Operation | Meaning |
|---|---|
| `Create()` | make an empty graph |
| `InsertVertex(G, v)` | add vertex v |
| `InsertEdge(G, u, v)` | add an edge between u and v |
| `DeleteVertex(G, v)` | remove v and all edges on it |
| `DeleteEdge(G, u, v)` | remove the edge between u and v |
| `IsEmpty(G)` | true if there is no vertex |
| `Adjacent(G, u)` | return the vertices next to u |

*In short:* **Graph ADT = vertices, edges and the operations to insert, delete, check and list neighbours.**

---

## 1.4 Representation of graphs

### (a) Adjacency matrix
A **square matrix of size n x n** where `a[i][j] = 1` if there is an edge from i to j, otherwise 0.

1. **Undirected graph:** the matrix is **symmetric**.
2. **Weighted graph:** store the **weight** instead of 1.
3. **Row sum** = degree of the vertex (out-degree in a digraph).
4. Space **O(n^2)**. Checking if an edge exists takes **O(1)**.
5. Wasteful for graphs with few edges (sparse graphs).

### (b) Adjacency list
An **array of n linked lists**. List i holds **all vertices adjacent to vertex i**.

1. Space **O(n + e)** where e = number of edges.
2. Good for sparse graphs. Finding all neighbours of a vertex is fast.
3. Checking one edge takes **O(degree)**.

### Node structure and declaration
```c
struct node { int vertex; struct node *next; };
struct node *adj[MAX];            /* adj[i] = head of the list of vertex i */
```

### Matrix versus list
| Adjacency matrix | Adjacency list |
|---|---|
| n x n array | array of linked lists |
| O(n^2) space | O(n + e) space |
| Edge check O(1) | Edge check O(degree) |
| Best for dense graphs | Best for sparse graphs |
| Easy to program | Needs pointers |

---

## 1.5 Worked representations (verified)


## 1.5.1 Example 1: Dec 2023/Jan 2024 Q.8(a) (undirected, vertices 0 to 3)
Edges read from the figure: **0-1, 0-2, 0-3, 1-3, 2-3** (5 edges). There is no edge between 1 and 2.

**Adjacency matrix** (symmetric, because the graph is undirected):
```
      0  1  2  3
  0 [ 0  1  1  1 ]
  1 [ 1  0  0  1 ]
  2 [ 1  0  0  1 ]
  3 [ 1  1  1  0 ]
```
**Adjacency list:**
```
 0 -> 1 -> 2 -> 3 -> NULL
 1 -> 0 -> 3 -> NULL
 2 -> 0 -> 3 -> NULL
 3 -> 0 -> 1 -> 2 -> NULL
```
Degrees: 0 has 3, 1 has 2, 2 has 2, 3 has 3. Sum of degrees = 10 = 2 x 5 edges, which is a good check.


## 1.5.2 Example 1b: Dec 2025/Jan 2026 Q.8(a) (undirected, vertices 1 to 4)
Edges read from the figure: **1-2, 1-3, 1-4, 2-3, 3-4** (5 edges). There is no edge between 2 and 4.

**Adjacency matrix:**
```
      1  2  3  4
  1 [ 0  1  1  1 ]
  2 [ 1  0  1  0 ]
  3 [ 1  1  0  1 ]
  4 [ 1  0  1  0 ]
```
**Adjacency list:**
```
 1 -> 2 -> 3 -> 4 -> NULL
 2 -> 1 -> 3 -> NULL
 3 -> 1 -> 2 -> 4 -> NULL
 4 -> 1 -> 3 -> NULL
```
Degrees: 3, 2, 3, 2. Sum = 10 = 2 x 5 edges, correct.


## 1.5.3 Example 2: June/July 2024 Supplementary Q.8(a) (directed, with a self loop)
Edges: A to B, A to C, B to D, B to E, C to D, D to D (self loop), D to E.

**Adjacency matrix** (row = from, column = to):
```
      A  B  C  D  E
  A [ 0  1  1  0  0 ]
  B [ 0  0  0  1  1 ]
  C [ 0  0  0  1  0 ]
  D [ 0  0  0  1  1 ]     <- D to D is the self loop, so the diagonal entry is 1
  E [ 0  0  0  0  0 ]
```
**Adjacency list:**
```
 A -> B -> C -> NULL
 B -> D -> E -> NULL
 C -> D -> NULL
 D -> D -> E -> NULL
 E -> NULL
```
This is a **digraph**, so the matrix is **not symmetric**.


## 1.5.4 Example 3: June/July 2025 Q.7(a) (directed)
Edges: 1 to 2, 2 to 3, 2 to 5, 3 to 1, 3 to 4, 5 to 4.

**Adjacency matrix:**
```
      1  2  3  4  5
  1 [ 0  1  0  0  0 ]
  2 [ 0  0  1  0  1 ]
  3 [ 1  0  0  1  0 ]
  4 [ 0  0  0  0  0 ]
  5 [ 0  0  0  1  0 ]
```
**Adjacency list:**
```
 1 -> 2 -> NULL
 2 -> 3 -> 5 -> NULL
 3 -> 1 -> 4 -> NULL
 4 -> NULL
 5 -> 4 -> NULL
```

*In short:* **Matrix = rows and columns of 0 and 1, list = each vertex followed by its neighbours. For a digraph follow the arrows only.**


## 1.6 Graph versus tree (compare)

| Tree | Graph |
|---|---|
| Has a **root**, hierarchical | No root |
| **No cycle** | Cycles are allowed |
| Exactly **n - 1 edges** for n nodes | Any number of edges |
| One path between two nodes | Many paths possible |
| Every node has one parent | No parent concept |
| Always connected | May be disconnected |
| Used for hierarchy and searching | Used for networks and maps |

*In short:* **A tree is a connected graph with no cycle.**
