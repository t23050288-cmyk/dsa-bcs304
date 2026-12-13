# BCS304 - June/July 2025 Makeup Exam
## Module 5: Graphs, Hashing and Priority Queues

---

## Q.8 b) Design the algorithm to traverse the graph using BFS and DFS. Traverse using BFS from the source vertex. [10]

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

### 2.4 BFS versus DFS

| BFS | DFS |
|---|---|
| Uses a **queue** | Uses a **stack** (or recursion) |
| Visits **level by level** | Goes **deep** first, then backtracks |
| Like level order of a tree | Like preorder of a tree |
| Finds the **shortest path** (fewest edges) in an unweighted graph | Does not give the shortest path |
| Needs more memory for wide graphs | Needs more memory for deep graphs |
| Used for shortest path, level problems | Used for cycle detection, topological order, components |

### 2.5.2 Example 2: June/July 2025 Makeup Q.8(b), BFS from the source vertex a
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

---

## Q.9 a) Write a note on static and dynamic hashing. [6]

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

## Q.9 b) Construct the OBST for (do, if, int, while) with p = (3, 3, 1, 1) and q = (2, 3, 1, 1, 1). [10]

### 5.1 Definition

An **optimal binary search tree** is a BST built from a **fixed set of sorted keys with known search probabilities** so that the **expected (average) cost of a search is the smallest possible**.

#### Why we need it
1. In an ordinary BST, the shape depends only on the **insertion order**, so a frequently searched key may sit deep in the tree.
2. In an OBST, **frequently searched keys are placed near the root** and rarely searched keys go lower.
3. Used in **compilers** (searching reserved words such as do, if, int, while) and in **dictionaries**.

#### Terms used
| Symbol | Meaning |
|---|---|
| a1 < a2 < ... < an | the keys in sorted order |
| p(i) | probability (or frequency) of a **successful search** for key ai |
| q(i) | probability of an **unsuccessful search** that falls in the gap between a(i) and a(i+1). q(0) is before a1, q(n) is after an |
| **Internal node** | holds a key |
| **External (failure) node** | a square leaf standing for a failed search, one per gap, so there are n + 1 of them |

#### Cost of a tree (root is at level 1)
**cost = sum of p(i) x level(ai)  +  sum of q(j) x ( level(external j) - 1 )**

### 5.2 Recurrence used to build the table

For every range of keys from i to j:

| Quantity | Formula |
|---|---|
| **W(i, j)** weight | W(i, j) = W(i, j-1) + p(j) + q(j), with W(i, i) = q(i) |
| **C(i, j)** cost | C(i, j) = W(i, j) + **min over k in (i+1 .. j)** of [ C(i, k-1) + C(k, j) ], with C(i, i) = 0 |
| **R(i, j)** root | the value of **k** that gives that minimum |

#### Steps
1. Fill W, C and R for ranges of **size 0**, then size 1, 2, 3 and so on up to n.
2. The **answer** is **C(0, n)** and the **root of the whole tree** is **R(0, n)**.
3. To draw the tree: root = key R(0, n). Its left subtree is the tree for the range (0, R-1), its right subtree is for (R, n). Repeat.
4. Time **O(n^3)**, or **O(n^2)** with the Knuth improvement (look only between R(i, j-1) and R(i+1, j)).

*In short:* **Build tables W, C, R from small ranges to large, pick the k that gives the minimum cost, and draw the tree from R.**

### 5.3 Worked example 1: June/July 2025 Makeup Q.9(b) (verified)

**Given:** n = 4. Keys (a1, a2, a3, a4) = (do, if, int, while). p = (3, 3, 1, 1). q = (2, 3, 1, 1, 1).

#### Step 1: ranges of size 0
W(i, i) = q(i) and C(i, i) = 0.
| | [0,0] | [1,1] | [2,2] | [3,3] | [4,4] |
|---|---|---|---|---|---|
| W | 2 | 3 | 1 | 1 | 1 |
| C | 0 | 0 | 0 | 0 | 0 |

#### Step 2: ranges of size 1
W(i, i+1) = W(i, i) + p(i+1) + q(i+1)
| Range | W | C | R |
|---|---|---|---|
| [0,1] | 2 + 3 + 3 = **8** | 8 | 1 |
| [1,2] | 3 + 3 + 1 = **7** | 7 | 2 |
| [2,3] | 1 + 1 + 1 = **3** | 3 | 3 |
| [3,4] | 1 + 1 + 1 = **3** | 3 | 4 |

#### Step 3: ranges of size 2
| Range | W | C = W + min(...) | R |
|---|---|---|---|
| [0,2] | 12 | 12 + 7 = **19** (k = 1: C(0,0) + C(1,2) = 7; k = 2: C(0,1) + C(2,2) = 8) | 1 |
| [1,3] | 9 | 9 + 3 = **12** (k = 2: 0 + C(2,3) = 3; k = 3: 7 + 0 = 7) | 2 |
| [2,4] | 5 | 5 + 3 = **8** (k = 3: 0 + C(3,4) = 3; k = 4: 3 + 0 = 3) | 3 |

#### Step 4: ranges of size 3
| Range | W | C | R |
|---|---|---|---|
| [0,3] | 14 | **25** | 2 |
| [1,4] | 11 | **19** | 2 |

#### Step 5: the whole range
| Range | W | C | R |
|---|---|---|---|
| **[0,4]** | **16** | **32** | **2** |

**Result:** The root is **R(0,4) = 2, the key "if"**. The minimum cost is **32**.

#### Building the tree
- Root = key 2 = **if**. Left keys: (0, 1) which is **do**. Right keys: (2, 4) which is **int, while**.
- For **[2,4]**, R = 3, so the root is **int**, with **while** as its right child.
```
                 if
               /    \
             do      int
                        \
                        while
```
#### Check of the cost from the definition
| Key | p | level | p x level |
|---|---|---|---|
| if | 3 | 1 | 3 |
| do | 3 | 2 | 6 |
| int | 1 | 2 | 2 |
| while | 1 | 3 | 3 |
| | | | **14** |

External nodes (failures) have levels 3, 3, 3, 4, 4, so their cost = 2x2 + 3x2 + 1x2 + 1x3 + 1x3 = **18**.
Total = 14 + 18 = **32**, which matches C(0,4).

---

## Q.9 c) Explain with an example: (i) HBLT (ii) WBLT. [4]

### 4.9 HBLT and WBLT with an example (June/July 2025 Makeup Q.9(c))

| HBLT (height biased) | WBLT (weight biased) |
|---|---|
| s = shortest path to a NULL (a **height-like** measure) | w = **number of nodes** in the subtree |
| Rule: **s(left) >= s(right)** | Rule: **w(left) >= w(right)** |
| Meld goes down the right spine, swaps on the way up | Meld can be done **top-down in one pass**, so it is faster |
| Right spine length at most log2(n + 1) | Same bound |

#### Example
```
        10                   Weights:  w(10)=5
       /  \                            w(7) = 3,  w(12) = 1
      7    12                          at 10: w(left)=3 >= w(right)=1  ok
     / \                               at 7 : w(left)=1 >= w(right)=1  ok
    9   15
```
Both are valid leftist trees. HBLT checks the **height measure s**, WBLT checks the **node count w**.

---

## Q.10 a) Define collision. Explain the methods to resolve collision. Explain linear probing for the data 12, 13, 15, 16, 74, 75, 83, 42. [8]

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

### 3.5.2 Example 2: June/July 2025 Makeup Q.10(a), keys 12, 13, 15, 16, 74, 75, 83, 42
The paper gives no table size, so the working assumption is **size 10** (write this line in the answer).
| Key | k mod 10 | Slots tried | Placed in |
|---|---|---|---|
| 12 | 2 | 2 | **2** |
| 13 | 3 | 3 | **3** |
| 15 | 5 | 5 | **5** |
| 16 | 6 | 6 | **6** |
| 74 | 4 | 4 | **4** |
| 75 | 5 | 5 (full), 6 (full), 7 | **7** (collision) |
| 83 | 3 | 3, 4, 5, 6, 7 (full), 8 | **8** (collision) |
| 42 | 2 | 2, 3, 4, 5, 6, 7, 8 (full), 9 | **9** (collision) |

**Final table:**
```
 [0] --   [1] --   [2] 12   [3] 13   [4] 74
 [5] 15   [6] 16   [7] 75   [8] 83   [9] 42
```

---

## Q.10 b) Explain Leftist tree with an example. [8]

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

## Q.10 c) Explain different hash functions. [4]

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
