# 1. Trees: Terminology, Binary Trees and Properties

Covers: "What is a tree? define complete binary tree, degree, level", "Define tree with six terminologies", "Tree representation", "Complete, full binary tree, height of a tree", "Compare graph with tree".

---

## 1.1 Tree

### Definition
A tree is a non-linear data structure that stores data in a hierarchy. It is a finite set of one or more nodes with one special node called the **root**, and the remaining nodes divided into disjoint sets, each of which is itself a tree (called a **subtree**).

### Points
1. A tree has exactly **one root** (the top node).
2. Every node except the root has exactly **one parent**.
3. A tree with `n` nodes has exactly **`n - 1` edges**.
4. There is **no cycle** in a tree. There is only one path between any two nodes.
5. It is used for file systems, expression evaluation, searching and databases.
6. It is non-linear because one node can have many children, not just one next node.

### Diagram
```
              A            <- root, level 1
           /  |  \
          B   C   D        <- level 2
         / \      |
        E   F     G        <- level 3 (E, F, G are leaves)
```

---

## 1.2 Tree terminology (learn these six first)

| Term | Meaning | In the diagram above |
|---|---|---|
| **Root** | The topmost node, it has no parent | A |
| **Parent** | A node that has children below it | A is parent of B, C, D |
| **Child** | A node directly below another node | B, C, D are children of A |
| **Siblings** | Children of the same parent | B, C, D are siblings |
| **Leaf (terminal node)** | A node with no children | E, F, C, G |
| **Internal (non-terminal) node** | A node with at least one child | A, B, D |
| **Degree of a node** | Number of children of that node | degree(A) = 3, degree(B) = 2 |
| **Degree of a tree** | Highest degree among all nodes | 3 |
| **Level of a node** | Root is level 1, children are level 2, and so on | E is at level 3 |
| **Height (depth) of a tree** | Number of levels, the maximum level | 3 |
| **Ancestor** | Any node on the path from root to that node | ancestors of E: B, A |
| **Descendant** | Any node below a node | descendants of A: all others |
| **Edge** | The link between a parent and a child | A-B |
| **Path** | A sequence of nodes joined by edges | A, B, E |
| **Forest** | A set of zero or more disjoint trees | if root A is removed, the subtrees at B, C, D form a forest |

*In short:* **Root at top, leaf at bottom, degree = number of children, level starts at 1 from the root.**

---

## 1.3 Binary tree

### Definition
A binary tree is a tree in which **every node has at most two children**, called the **left child** and the **right child**. It may also be empty.

### Points
1. Maximum degree of any node is 2.
2. The left and right subtrees are **different**: a left child is not the same as a right child.
3. A binary tree can be empty (no node at all).
4. Maximum number of nodes at level `i` is **2^(i-1)**.
5. Maximum number of nodes in a binary tree of height (depth) `k` is **2^k - 1**.
6. For any non-empty binary tree: **n0 = n2 + 1**, where n0 = number of leaves and n2 = number of nodes with two children.
7. A binary tree with `n` nodes has **n - 1 edges**.

### Diagram
```
          10
         /  \
        20   30
       /  \     \
     40   50     60
```
Root = 10. Leaves = 40, 50, 60. n0 = 3, n2 = 2, so n0 = n2 + 1 is true.

*In short:* **Binary tree = at most 2 children, max nodes at level i is 2^(i-1), max nodes of height k is 2^k - 1, leaves = two-child nodes + 1.**

---

## 1.4 Kinds of binary trees

### Skewed binary tree
All nodes have only a left child (left skewed) or only a right child (right skewed).
```
 A              A
  \            /
   B          B
    \        /
     C      C
 right skewed   left skewed
```

### Full binary tree
A binary tree of height `k` that has exactly **2^k - 1** nodes, so every level is completely filled.
```
          A
        /   \
       B     C
      / \   / \
     D   E F   G        height 3, 7 nodes = 2^3 - 1
```
Every node has either 0 or 2 children, and all leaves are at the same level.

### Complete binary tree
A binary tree in which **all levels are completely filled except possibly the last**, and the last level is filled **from left to right** with no gaps.
```
          A
        /   \
       B     C
      / \   /
     D   E F           complete: last level filled left to right
```

### Difference table

| Full binary tree | Complete binary tree |
|---|---|
| Every level is completely filled | All levels full except the last |
| Has exactly 2^k - 1 nodes | Can have any number of nodes from 2^(k-1) to 2^k - 1 |
| Every node has 0 or 2 children | A node can have only a left child |
| Every full binary tree is complete | A complete tree need not be full |

*In short:* **Full = every level filled. Complete = filled left to right, last level may be partial.**

---

## 1.5 Graph versus Tree (compare)

| Tree | Graph |
|---|---|
| Hierarchical, has a root | No root, no hierarchy |
| No cycles | Cycles are allowed |
| Exactly one path between two nodes | May be many paths |
| n nodes always have n - 1 edges | Any number of edges |
| Each node has exactly one parent | A node can have many "parents" |
| Edges are always directed from parent to child | Edges can be directed or undirected |
| Used for hierarchy, expressions, searching | Used for networks, maps, relations |

*In short:* **A tree is a connected graph with no cycle.**
