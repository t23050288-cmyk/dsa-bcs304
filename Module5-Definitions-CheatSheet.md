# Module 5: All Definitions Cheat Sheet (Graphs, Hashing, Priority Queues)

> Read this once before the exam. Each term: **simple definition, key points, memory line.**

---

## GRAPHS

## 1. Graph
**What it is:** A set of **vertices V** joined by **edges E**, written G = (V, E).
**Memory line:** *Undirected has lines, directed has arrows.*

## 2. Graph terms (the four that are always asked)
- **Digraph:** every edge has a direction (arrow).
- **Weighted graph:** every edge has a number on it (cost or distance).
- **Self loop:** an edge from a vertex to **itself**.
- **Parallel edges:** **two or more edges** between the **same pair** of vertices.
- Also: **vertex** (a node), **connected graph** (a path between every pair), **degree** (edges on a vertex).

## 3. Adjacency matrix and adjacency list
- **Matrix:** n x n table of 0 and 1. Undirected gives a **symmetric** matrix. Space **O(n^2)**.
- **List:** array of linked lists, each holds the neighbours. Space **O(n + e)**.
**Memory line:** *Matrix = grid of 0 and 1. List = vertex followed by neighbours.*

## 4. Graph versus tree
A tree is a **connected graph with no cycle**, has a root and **n - 1 edges**. A graph can have cycles and any number of edges.

## 5. BFS and DFS
- **BFS:** **queue**, level by level, gives the shortest path in an unweighted graph.
- **DFS:** **stack** or recursion, goes deep first, then backtracks.
- Both take **O(n + e)** with lists and **O(n^2)** with a matrix. State the neighbour order you used.
**Memory line:** *BFS = Queue = Broad. DFS = Stack = Deep.*

## 6. Elementary graph operations
Add vertex, add edge, delete vertex, delete edge, display, **traversal (BFS, DFS)**, connected components, spanning tree.

---

## HASHING

## 7. Hashing
**What it is:** Finding a record directly by converting its **key** into an **address** with a **hash function**. Search is **O(1)** on average.

## 8. Hash functions
**Division (k mod m)**, **mid-square**, **folding** (shift and boundary), **digit extraction**, **multiplication**. A good one is fast, spreads keys evenly and uses the whole key.

## 9. Collision
**What it is:** Two different keys give the **same address**.
**Methods:** **open addressing** (linear probing, quadratic probing, double hashing) and **chaining**.

## 10. Linear probing
Try slot (h(k) + 1), (h(k) + 2), ... with wrap-around until an empty slot is found. Problem: **primary clustering**.
**Memory line:** *Slot taken, move to the next one.*

## 11. Chained hashing
Each slot holds a **linked list** of keys. Table never fills, deletion is easy, but extra pointer memory is needed.

## 12. Static hashing
**Fixed number of buckets.** Overflow goes to an overflow chain. Resizing needs full rehashing.

## 13. Dynamic hashing
Table **grows and shrinks** with the data.
- **With directory (extendible):** directory of 2^d entries indexed by the first d bits, a full bucket **splits**, the directory **doubles** only when local depth equals global depth.
- **Directory-less (linear hashing):** no directory, one bucket split at a time using a **split pointer**.
**Memory line:** *Static = fixed, overflows. Dynamic = splits as it grows.*

---

## PRIORITY QUEUES

## 14. Priority queue
**What it is:** A queue where the **highest priority element leaves first**. Implemented best with a **heap**, so insert and delete are **O(log n)**.

## 15. Max heap
Complete binary tree where **every node >= its children**. Parent of i is i/2, children are 2i and 2i + 1.

## 16. Double ended priority queue (DEPQ)
Supports both **delete min** and **delete max**. Built as a **min-max heap** or two heaps.

## 17. Leftist tree
Binary tree where **s(left) >= s(right)** at every node, with s(NULL) = 0 and s(x) = 1 + min(s(left), s(right)). It melds in **O(log n)**.
- **HBLT:** based on **height** s.
- **WBLT:** based on **weight** (number of nodes).
**Memory line:** *Leftist = left side is heavier, right side is short.*

## 18. Optimal binary search tree
BST built from keys with **known search probabilities** to give the **smallest expected search cost**. Tables **W, C, R**, root = R(0, n), cost = C(0, n).
**Memory line:** *Frequent keys near the root.*
