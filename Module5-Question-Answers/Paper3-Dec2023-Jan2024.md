# BCS304 - Dec 2023/Jan 2024 Exam
## Module 5: Graphs, Hashing and Priority Queues

---

## Q.8 a) Define graph. Show the adjacency matrix and adjacency list representation of the graph given. [6]

### 1.1 Graph

#### Definition
A **graph G = (V, E)** is a set **V of vertices (nodes)** together with a set **E of edges** that join pairs of vertices.

#### Points
1. A vertex stores information. An edge shows a **relation** between two vertices.
2. **Undirected graph:** an edge (u, v) is the same as (v, u), a two-way link.
3. **Directed graph (digraph):** an edge <u, v> goes **from u to v only**, shown with an arrow.
4. A graph with **n** vertices and no repeated edges has at most **n(n-1)/2** edges (undirected) or **n(n-1)** edges (directed).
5. Used for road maps, networks, social media, and scheduling.

#### Diagram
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

### 1.4 Representation of graphs

#### (a) Adjacency matrix
A **square matrix of size n x n** where `a[i][j] = 1` if there is an edge from i to j, otherwise 0.

1. **Undirected graph:** the matrix is **symmetric**.
2. **Weighted graph:** store the **weight** instead of 1.
3. **Row sum** = degree of the vertex (out-degree in a digraph).
4. Space **O(n^2)**. Checking if an edge exists takes **O(1)**.
5. Wasteful for graphs with few edges (sparse graphs).

#### (b) Adjacency list
An **array of n linked lists**. List i holds **all vertices adjacent to vertex i**.

1. Space **O(n + e)** where e = number of edges.
2. Good for sparse graphs. Finding all neighbours of a vertex is fast.
3. Checking one edge takes **O(degree)**.

#### Node structure and declaration
```c
struct node { int vertex; struct node *next; };
struct node *adj[MAX];            /* adj[i] = head of the list of vertex i */
```

#### Matrix versus list
| Adjacency matrix | Adjacency list |
|---|---|
| n x n array | array of linked lists |
| O(n^2) space | O(n + e) space |
| Edge check O(1) | Edge check O(degree) |
| Best for dense graphs | Best for sparse graphs |
| Easy to program | Needs pointers |

### 1.5.1 Example 1: Dec 2023/Jan 2024 Q.8(a) (undirected, vertices 0 to 3)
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

---

## Q.8 b) Define the terminologies with examples: (i) Digraph (ii) Weighted graph (iii) Self loop (iv) Parallel edges. [8]

### 1.2 Graph terminology (learn these, they come as 4-mark questions)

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

#### Diagram of the four most asked terms
```
 Self loop        Parallel edges       Weighted           Digraph
    (D)@            A ======= B       A --4-- B         A ----> B
```
*In short:* **Loop = edge to itself. Parallel = two edges, same pair. Weighted = numbers on edges. Digraph = arrows.**

---

## Q.8 c) Explain in detail elementary graph operations. [6]

### 2.1 Elementary graph operations

#### Definition
Elementary graph operations are the **basic actions** done on a graph. The two main ones are **traversal** (visit every vertex) and finding **connected components**, supported by simple operations like adding and removing vertices and edges.

#### List of operations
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

#### Points
1. **Traversal** means visiting every vertex **exactly once**.
2. Traversals need a **visited[ ]** array so that no vertex is visited twice.
3. In a **connected** graph, one traversal from any start reaches every vertex.
4. In a **disconnected** graph, one traversal reaches only one component. The traversal is repeated from every unvisited vertex.
5. BFS and DFS can find **connected components** and **spanning trees**.

*In short:* **Add and delete vertices and edges, then traverse with BFS (queue) or DFS (stack).**

### 2.2 Depth First Search (DFS)

#### Definition
DFS visits a vertex, then moves to **one unvisited neighbour and keeps going deeper** until stuck, then **backtracks** and tries the next neighbour. It works like the preorder traversal of a tree.

#### Rules (uses a stack or recursion)
1. **Rule 1:** Visit an unvisited neighbour, mark it visited, display it, and **push** it on the stack.
2. **Rule 2:** If there is no unvisited neighbour, **pop** a vertex from the stack.
3. **Rule 3:** Repeat until the stack is empty.

#### Algorithm (recursive)
```
DFS(v):
    mark v as visited
    print v
    for every vertex w adjacent to v
        if w is not visited
            DFS(w)
```

#### C function (adjacency matrix)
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

### 2.3 Breadth First Search (BFS)

#### Definition
BFS visits the start vertex, then **all its neighbours**, then **all neighbours of those**, and so on, **level by level**. It works like the level order traversal of a tree.

#### Rules (uses a queue)
1. **Rule 1:** Visit all unvisited neighbours of the current vertex, mark each visited, display it, and **insert it in the queue**.
2. **Rule 2:** If no unvisited neighbour is left, **remove the front vertex** from the queue and continue from it.
3. **Rule 3:** Repeat until the queue is empty.

#### Algorithm
```
BFS(s):
    mark s visited, print s, insert s in queue
    while queue is not empty
        v = remove front of queue
        for every vertex w adjacent to v
            if w is not visited
                mark w visited, print w, insert w in queue
```

#### C function (adjacency matrix)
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

## Q.9 a) What is collision? What are the methods to resolve collision? Explain linear probing with an example. [7]

### 3.4 Collision and collision resolution

#### Definition
A **collision** occurs when **two different keys hash to the same address**.

#### Methods to resolve collision
There are two families.

**A. Open addressing (closed hashing):** find another empty slot **inside the table**.
| Method | Next position tried |
|---|---|
| **Linear probing** | (h(k) + i) mod m for i = 0, 1, 2, ... (try the next slot, then the next) |
| **Quadratic probing** | (h(k) + i x i) mod m |
| **Double hashing** | (h1(k) + i x h2(k)) mod m, using a second hash function |

**B. Chaining (open hashing, separate chaining):** each table slot holds a **linked list** of all keys that hash there. No key is ever moved elsewhere in the table.

#### Linear probing: algorithm
```
insert(key):
    i = key mod m
    while table[i] is not empty:
        i = (i + 1) mod m          /* try the next slot, wrap around */
    table[i] = key
```
#### C function (verified program `programs/HashTable.c`)
```c
#define M 10
int table[M];                       /* -1 means empty */

void insertLP(int key) {
    int i = key % M, count = 0;
    while (table[i] != -1 && count < M) { i = (i + 1) % M; count++; }
    if (count == M) { printf("table full\n"); return; }
    table[i] = key;
}
```

#### Problem with linear probing
**Primary clustering:** keys pile up into long runs of filled slots, so later keys need more probes.

*In short:* **Collision = same address. Fix it by moving to another slot (probing) or by hanging a list at the slot (chaining).**

### 3.5.1 Example 1: June/July 2024 Supplementary Q.10(a), keys 72, 27, 36, 24, 63, 81, 92, 101, table size 10
| Key | k mod 10 | Slots tried | Placed in |
|---|---|---|---|
| 72 | 2 | 2 | **2** |
| 27 | 7 | 7 | **7** |
| 36 | 6 | 6 | **6** |
| 24 | 4 | 4 | **4** |
| 63 | 3 | 3 | **3** |
| 81 | 1 | 1 | **1** |
| 92 | 2 | 2 (full), 3 (full), 4 (full), 5 | **5** (collision) |
| 101 | 1 | 1, 2, 3, 4, 5, 6, 7 (all full), 8 | **8** (collision) |

**Final table:**
```
 [0] --   [1] 81   [2] 72   [3] 63   [4] 24
 [5] 92   [6] 36   [7] 27   [8] 101  [9] --
```
Collisions: 2 (keys 92 and 101).

---

## Q.9 b) Explain in detail about static and dynamic hashing. [6]

### 3.7 Static hashing

#### Definition
In **static hashing** the **number of buckets is fixed** when the table is created, and the hash function never changes. Every key always maps to the same bucket.

#### Structure
1. The table has **b buckets**, each with **s slots**.
2. h(k) gives a bucket number from 0 to b - 1.
3. **Overflow:** if the home bucket is full, the extra key goes to an **overflow bucket** (overflow chaining) or the next free bucket (open addressing).

#### Operations
- **Search:** compute h(k), look in that bucket and in its overflow chain.
- **Insert:** compute h(k), place in the first free slot of that bucket, otherwise in overflow.
- **Delete:** find the key and remove it, then mark the slot free.

#### Worked example (verified): 5 buckets, 2 slots each, h(k) = k mod 5, keys 10, 15, 20, 6, 11, 21, 3, 8
| Bucket | Primary slots | Overflow |
|---|---|---|
| 0 | 10, 15 | **20** |
| 1 | 6, 11 | **21** |
| 2 | empty | |
| 3 | 3, 8 | |
| 4 | empty | |
Keys 20 and 21 found their buckets full, so they go to overflow chains.

#### Disadvantages
1. If the number of keys grows, **many overflows** happen and searching becomes slow.
2. If you make the table big enough in advance, **space is wasted** when there are few keys.
3. To resize, **all keys must be rehashed** into a new table.

### 3.8 Dynamic hashing

#### Definition
In **dynamic hashing** the **table grows and shrinks as keys are added or removed**, so there are no long overflow chains and no full rehash.

#### Two techniques
**(i) Dynamic hashing using a directory (extendible hashing)**
1. A **directory** of 2^d pointers is kept. d is the **global depth**.
2. The hash value of a key is written in **binary**. The **first d bits** pick a directory entry, which points to a **bucket**.
3. Each bucket has a **local depth** (how many bits it really uses).
4. **Insert:** go to the bucket. If it has room, store the key. If it is **full**:
   - if local depth < global depth, **split** just that bucket and update the directory pointers.
   - if local depth = global depth, **double the directory** (d = d + 1) and then split.
5. Several directory entries can **point to the same bucket**.

**(ii) Directory-less dynamic hashing (linear hashing)**
1. **No directory** is stored. The buckets are placed one after another in memory, so bucket n is found by address.
2. The table grows **one bucket at a time**, always splitting the bucket pointed to by a **split pointer**, in order.
3. Two hash functions are used, h(k) = k mod 2^i and h(k) = k mod 2^(i+1).
4. **Advantage:** saves the directory memory, and the growth is smooth.
5. **Disadvantage:** the bucket that overflows may not be the one that is split, so temporary overflow chains appear.

#### Worked trace of extendible hashing (verified), bucket size 2, 4-bit hash values, directory uses the leading bits
| Insert | Hash (4 bits) | What happens | Global depth |
|---|---|---|---|
| 1 | 0001 | goes in bucket for bit 0: [1] | 1 |
| 4 | 0100 | same bucket has room: [1, 4] | 1 |
| 5 | 0101 | bucket [1, 4] is full, local = global, **directory doubles**, bucket splits into [1] (00) and [4, 5] (01) | **2** |
| 7 | 0111 | goes to bucket 01 which holds [4, 5] and is full, local = global, **directory doubles again** and the bucket splits into [4, 5] (010) and [7] (011) | **3** |

Final directory (global depth 3):
```
 000 -> [1]      001 -> [1]       (same bucket, local depth 2)
 010 -> [4, 5]   011 -> [7]
 1xx -> one bucket for all hash values that start with 1
```
Note how **000 and 001 share one bucket**. This is normal.

#### Static versus dynamic hashing
| Static hashing | Dynamic hashing |
|---|---|
| Fixed number of buckets | Buckets are added or removed as needed |
| **Overflow chains** grow when the table fills | Few or no overflow chains |
| Resizing needs **rehashing everything** | Only **one bucket is split** at a time |
| Simple, no extra structure | Needs a **directory** (or split pointer) |
| Good when the number of keys is known | Good when the number of keys changes |
| Wastes space or overflows | Uses space efficiently |

*In short:* **Static = fixed buckets, overflow when full. Dynamic = buckets split and grow with the data, using a directory of leading bits.**

---

## Q.9 c) Discuss Leftist trees with an example. [7]

### 4.5 Leftist tree

#### Why we need it
A heap is fast for insert and delete, but **joining (melding) two heaps** takes **O(n)** time. A **leftist tree** melds two priority queues in **O(log n)** time.

#### Definition
A **leftist tree** is a **binary tree** in which **for every internal node, the shortest path from the node to a NULL (external) node on its left side is at least as long as on its right side**. This **shortest path length** is called **s(x)**, also called the **rank**.

- **s(x) = 0** for a NULL node.
- **s(x) = 1 + min( s(left), s(right) )** for every other node.
- **Leftist property:** **s(left child) >= s(right child)** at every node.

#### Points
1. A leftist tree leans to the **left**, so its **right spine is short**, and the right spine has at most **log2(n + 1)** nodes.
2. All operations (insert, delete min, meld) are done using **meld on the right spine**, so each takes **O(log n)**.
3. A leftist tree is **not** necessarily a complete binary tree.
4. A **min leftist tree** also keeps **parent <= children**. A **max leftist tree** keeps **parent >= children**.
5. Two kinds are defined by how the shortest path is measured:
   - **HBLT** (height biased leftist tree): s is measured by **height**, the number of nodes on the shortest path to a NULL link.
   - **WBLT** (weight biased leftist tree): s is measured by **weight**, the **number of nodes** in the subtree. At every node, **weight(left) >= weight(right)**.

#### C declaration
```c
struct leftist {
    int key;                    /* data */
    int shortest;               /* s value */
    struct leftist *left, *right;
};
```
Verified program: `programs/LeftistTree.c`.

*In short:* **Leftist tree = s(left) >= s(right) everywhere, so the right side is short and melding is O(log n).**

### 4.6 Melding two min leftist trees

#### Algorithm
```
meld(a, b):
    if a is empty return b ; if b is empty return a
    make sure a has the smaller key (swap a and b if not)
    a.right = meld(a.right, b)            /* merge along the right spine */
    if s(a.left) < s(a.right)             /* leftist property broken */
        swap a.left and a.right
    s(a) = s(a.right) + 1
    return a
```
#### Steps in words
1. Compare the **two roots**, the smaller one stays the root.
2. **Recursively meld** the right subtree of that root with the other tree.
3. After coming back up, **swap the children** at any node where s(left) < s(right).
4. Update s values on the way back.

#### Insert and delete using meld
- **Insert x:** make a one-node tree and **meld** it with the tree.
- **Delete min:** remove the root and **meld its left and right subtrees**.

### 4.7 Worked example: Model paper Q.10(b), meld the two min leftist trees (verified)

**Tree A** (root 2, s = 2):
```
          2
         / \
        7   50
       /    /
     11   80
     /
   13
```
**Tree B** (root 5, s = 2):
```
          5
         / \
        9    8
       /    /
     12   10
    /  \   /
  20   18 15
```
#### Working along the right spines
- Right spine of A: **2, 50**. Right spine of B: **5, 8**.
- Merge the two spines in sorted order: **2, 5, 8, 50**.
- The smaller root is 2, so 2 stays the root. 2's right subtree (rooted at 50) is melded with B (rooted at 5). Then 5 stays and its right subtree 8 melds with 50, then 8 stays and 50 is attached below it. On the way back up, any node with s(left) < s(right) has its children swapped.

#### Result (verified by program; every node has s(left) >= s(right))
```
              2
            /   \
           5      7
         /   \    /
        8     9  11
       / \    /   /
     10  50  12  13
     /   /  /  \
   15  80  20  18
```
All 14 keys are present: 2, 5, 7, 8, 9, 10, 11, 12, 13, 15, 18, 20, 50, 80. Root = 2 (the minimum).

---

## Q.10 a) Explain different types of hash function with example. [6]

### 3.3 Different types of hash functions (verified examples)

| No. | Method | Idea | Example |
|---|---|---|---|
| 1 | **Division (modulo)** | h(k) = k mod m. Choose m as a **prime number** for better spread | 1234 mod 10 = **4**, and 1234 mod 11 = **2** |
| 2 | **Mid-square** | Square the key, take the **middle digits** as the address | 123 x 123 = 15129, middle two digits = **51** |
| 3 | **Folding (shift)** | Cut the key into equal parts and **add** the parts | 123456789 gives 123 + 456 + 789 = 1368, last 3 digits = **368** |
| 4 | **Folding (boundary)** | Same, but **reverse every alternate part** before adding | 123 + 654 + 789 = **1566** |
| 5 | **Digit extraction** | Pick certain digits of the key | key 7392416, digits at positions 2, 4, 6 give **321** |
| 6 | **Multiplication** | h(k) = floor( m x frac(k x A) ), with A about 0.618 | k = 123, m = 100: 123 x 0.618 = 76.014, fractional part 0.014, so floor(1.4) = **1** |
| 7 | **String key** | Add the ASCII codes of the characters, then take mod m | "ABC" = 65 + 66 + 67 = 198, 198 mod 11 = **0** |

*In short:* **Division, mid-square, folding, digit extraction, multiplication.** Write the three you remember best with one number example each.

---
