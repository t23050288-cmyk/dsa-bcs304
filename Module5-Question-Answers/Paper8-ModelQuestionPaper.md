# BCS304 - Model Question Paper I (2023-24 CBCS Scheme)
## Module 5: Graphs, Hashing and Priority Queues

---

## Q.07 a) Design an algorithm to traverse a graph using Depth First Search (DFS). Apply DFS for the graph given. [8]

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

### 2.5.1 Example 1: June/July 2025 Q.7(b) and Model Q.07(a)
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

---

## Q.09 a) What is chained hashing? Discuss its pros and cons. Construct the hash table for keys 7, 24, 18, 52, 36, 54, 11, 23 in a chained hash table of 9 locations, h(k) = k mod m. [10]

### 3.6 Chained hashing (separate chaining)

#### Definition
In **chained hashing**, every slot of the table is the **head of a linked list**, and all keys with the same hash value are kept in that list.

#### Pros and cons
| Advantages | Disadvantages |
|---|---|
| Table **never gets full**, any number of keys fit | Extra **memory for pointers** |
| Deletion is **easy** (remove a node) | Searching a long chain is slow |
| Performance drops **slowly** as the load grows | Poor cache use because nodes are scattered |
| No clustering | Needs dynamic memory allocation |

#### Worked example: Model Q.09(a), keys 7, 24, 18, 52, 36, 54, 11, 23, table of 9 locations, h(k) = k mod 9
| Slot | Keys | Slot | Keys |
|---|---|---|---|
| 0 | 18, 36, 54 | 5 | 23 |
| 1 | empty | 6 | 24 |
| 2 | 11 | 7 | 7, 52 |
| 3 | empty | 8 | empty |
| 4 | empty | | |

(18, 36 and 54 all give 0. 7 and 52 both give 7.)
```
 [0] -> 18 -> 36 -> 54 -> NULL
 [1] -> NULL
 [2] -> 11 -> NULL
 [3] -> NULL     [4] -> NULL
 [5] -> 23 -> NULL
 [6] -> 24 -> NULL
 [7] -> 7 -> 52 -> NULL
 [8] -> NULL
```
Load factor = 8 keys / 9 slots = 0.89. Average chain length is under 1 per slot, which gives fast searching.

*In short:* **Chaining = a linked list hanging from each slot. The table never overflows.**

---

## Q.09 b) Define the leftist tree. Give its declaration in C. Check whether the given binary tree is a leftist tree or not. [5]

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

### 4.8 Worked example: Model paper Q.09(b), is the tree leftist?

**Method:** write **s(x)** at every node (leaf = 1, NULL = 0, s = 1 + min of children), then check **s(left) >= s(right)** at every node.

#### Tree 1 (root 4)
```
                 4 (s=3)
               /          \
          5 (s=2)         8 (s=2)
          /     \         /     \
     9 (s=1)  13 (s=1)  20 (s=2)  25 (s=1)
                         /    \
                    40 (s=1) 90 (s=1)
```
| Node | s(left) | s(right) | Check |
|---|---|---|---|
| 4 | 2 | 2 | ok |
| 5 | 1 | 1 | ok |
| 8 | 2 | 1 | ok |
| 20 | 1 | 1 | ok |

**Every node satisfies s(left) >= s(right), so tree 1 is a leftist tree.**

#### Tree 2 (root 1)
```
                 1 (s=3)
               /          \
          2 (s=2)         3 (s=2)
          /     \         /     \
     4 (s=2)  5 (s=1)  6 (s=1)  7 (s=1)
     /   \      /
  8 (s=1) 9 (s=1) 10 (s=1)
```
| Node | s(left) | s(right) | Check |
|---|---|---|---|
| 1 | 2 | 2 | ok |
| 2 | 2 | 1 | ok |
| 3 | 1 | 1 | ok |
| 4 | 1 | 1 | ok |
| 5 | 1 | 0 | ok |

**Every node satisfies the property, so tree 2 is also a leftist tree.**

*In short:* **Write s at every node, and tree is leftist if s(left) >= s(right) everywhere.**

---

## Q.09 c) What is dynamic hashing? Explain (i) Dynamic hashing using directories (ii) Directory less dynamic hashing. [5]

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

## Q.10 a) What is a priority queue? Demonstrate functions in C to implement the max priority queue: insert, delete, display. [10]

### 4.1 Priority queue

#### Definition
A **priority queue** is a queue in which **every element has a priority**, and the element with the **highest priority is removed first**, whatever the order of arrival. If two elements have the same priority, they leave in first come first served order.

#### Points
1. Ordinary queue: **first in, first out**. Priority queue: **highest priority out first**.
2. **Max priority queue:** the **largest** key is removed first (`deleteMax`).
3. **Min priority queue:** the **smallest** key is removed first (`deleteMin`).
4. Operations: **insert**, **delete the highest (or lowest) priority element**, **display / find the top**.
5. Can be implemented with an **unsorted array**, a **sorted array**, a **linked list**, or best of all a **heap**.
6. Uses: CPU job scheduling, hospital emergency queue, event simulation, Dijkstra's shortest path, Huffman coding.

#### Time of each implementation
| Implementation | Insert | Delete max |
|---|---|---|
| Unsorted array | O(1) | O(n) |
| Sorted array | O(n) | O(1) |
| **Heap** | **O(log n)** | **O(log n)** |

*In short:* **Priority queue = highest priority leaves first, and a heap makes both insert and delete O(log n).**

### 4.2 Max heap (the structure used)

#### Definition
A **max heap** is a **complete binary tree** in which **every node is greater than or equal to its children**. The largest element is at the **root**.

#### Array storage (index from 1)
- Parent of node i = **i / 2**
- Left child = **2i**, right child = **2i + 1**

#### Diagram: after inserting 20, 12, 35, 15, 10, 40, 25
```
              40
            /    \
          15      35
         /  \    /  \
       12   10  20   25
 array: [1]=40 [2]=15 [3]=35 [4]=12 [5]=10 [6]=20 [7]=25
```

### 4.3 Max priority queue functions in C (verified, `programs/MaxPriorityQueue.c`)

#### Insert
Put the new element at the **next free leaf** and **move it up** while it is bigger than its parent.
```c
#define MAX 20
int heap[MAX + 1], n = 0;

void insert(int x) {
    int i;
    if (n == MAX) { printf("FULL\n"); return; }
    i = ++n;
    while (i > 1 && heap[i / 2] < x) {      /* parent is smaller */
        heap[i] = heap[i / 2];             /* move parent down  */
        i /= 2;
    }
    heap[i] = x;
}
```
#### Delete the maximum
Remove the **root**, put the **last element** at the root, and **move it down** by swapping with the larger child.
```c
int deleteMax(void) {
    int item, last, i, child;
    if (n == 0) { printf("EMPTY\n"); return -1; }
    item = heap[1]; last = heap[n--];
    for (i = 1, child = 2; child <= n; i = child, child *= 2) {
        if (child < n && heap[child] < heap[child + 1]) child++;   /* pick larger child */
        if (last >= heap[child]) break;
        heap[i] = heap[child];
    }
    heap[i] = last;
    return item;
}
```
#### Display
```c
void display(void) { int i; for (i = 1; i <= n; i++) printf("%d ", heap[i]); printf("\n"); }
```

#### Output of the program (inserting 20, 12, 35, 15, 10, 40, 25)
```
after insert 20: 20
after insert 12: 20 12
after insert 35: 35 12 20
after insert 15: 35 15 20 12
after insert 10: 35 15 20 12 10
after insert 40: 40 15 35 12 10 20
after insert 25: 40 15 35 12 10 20 25
deleteMax = 40  ->  35 15 25 12 10 20
deleteMax = 35  ->  25 15 20 12 10
```
Both insert and deleteMax take **O(log n)** time.

---

## Q.10 b) Define min leftist tree. Meld the given min leftist trees. [5]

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

## Q.10 c) Define hashing. Explain different hashing functions with examples. Discuss the properties of a good hash function. [5]

### 3.1 Hashing

#### Definition
**Hashing** is a technique to store and find data **directly**, using a **hash function** that converts a **key** into an **address (index)** in a table called the **hash table**.

#### Points
1. Search, insert and delete take **O(1)** time on average, much faster than searching a list.
2. **Hash function h(k)** maps a key k to a table index from 0 to m - 1.
3. The table is divided into **buckets**. Each bucket has one or more **slots**.
4. **Identifier density** = n / T (keys stored / total possible keys). **Loading density (load factor)** = n / (s x b), where s = slots per bucket and b = number of buckets.
5. If two keys give the **same address**, a **collision** happens. If a bucket has no room left, an **overflow** happens.

#### Diagram
```
 key 72 ---> h(72) = 72 mod 10 = 2 ---> [2] 72
 key 27 ---> h(27) = 27 mod 10 = 7 ---> [7] 27
 hash table:  [0] [1] [2]=72 [3] [4] [5] [6] [7]=27 [8] [9]
```
*In short:* **Hashing = key goes through a function and lands straight at its address.**

### 3.2 Properties of a good hash function
1. **Easy and fast** to compute.
2. **Uniform distribution:** spreads the keys evenly over the table.
3. **Few collisions.**
4. Uses **all parts of the key**.
5. **Deterministic:** the same key always gives the same address.
6. The address always lies **within the table range** (0 to m - 1).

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
