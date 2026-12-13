# 4. Priority Queues, Double Ended Priority Queues and Leftist Trees

Covers: "What is a priority queue, functions for max priority queue", "Describe double ended priority queue", "Leftist trees with example", "Define min leftist tree and meld", "HBLT and WBLT", "Check whether the given tree is leftist", "Write the declaration of a leftist tree in C".

---

## 4.1 Priority queue

### Definition
A **priority queue** is a queue in which **every element has a priority**, and the element with the **highest priority is removed first**, whatever the order of arrival. If two elements have the same priority, they leave in first come first served order.

### Points
1. Ordinary queue: **first in, first out**. Priority queue: **highest priority out first**.
2. **Max priority queue:** the **largest** key is removed first (`deleteMax`).
3. **Min priority queue:** the **smallest** key is removed first (`deleteMin`).
4. Operations: **insert**, **delete the highest (or lowest) priority element**, **display / find the top**.
5. Can be implemented with an **unsorted array**, a **sorted array**, a **linked list**, or best of all a **heap**.
6. Uses: CPU job scheduling, hospital emergency queue, event simulation, Dijkstra's shortest path, Huffman coding.

### Time of each implementation
| Implementation | Insert | Delete max |
|---|---|---|
| Unsorted array | O(1) | O(n) |
| Sorted array | O(n) | O(1) |
| **Heap** | **O(log n)** | **O(log n)** |

*In short:* **Priority queue = highest priority leaves first, and a heap makes both insert and delete O(log n).**

---

## 4.2 Max heap (the structure used)

### Definition
A **max heap** is a **complete binary tree** in which **every node is greater than or equal to its children**. The largest element is at the **root**.

### Array storage (index from 1)
- Parent of node i = **i / 2**
- Left child = **2i**, right child = **2i + 1**

### Diagram: after inserting 20, 12, 35, 15, 10, 40, 25
```
              40
            /    \
          15      35
         /  \    /  \
       12   10  20   25
 array: [1]=40 [2]=15 [3]=35 [4]=12 [5]=10 [6]=20 [7]=25
```

---

## 4.3 Max priority queue functions in C (verified, `programs/MaxPriorityQueue.c`)

### Insert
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
### Delete the maximum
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
### Display
```c
void display(void) { int i; for (i = 1; i <= n; i++) printf("%d ", heap[i]); printf("\n"); }
```

### Output of the program (inserting 20, 12, 35, 15, 10, 40, 25)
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

## 4.4 Double ended priority queue (DEPQ)

### Definition
A **double ended priority queue** supports **both** operations on the same structure: **delete the smallest element and delete the largest element**, as well as insert.

### Operations
1. **Insert** an element.
2. **Delete min** (remove the smallest).
3. **Delete max** (remove the largest).
4. Find min and find max.

### Points
1. A normal priority queue gives only one end (min or max). A DEPQ gives **both**.
2. Implemented as a **min-max heap**, a **deap**, or **two heaps** (one min heap and one max heap kept together).
3. **Min-max heap:** levels alternate between a **min level** and a **max level**. The root is the **minimum**, and the **maximum is one of the root's two children**.
4. All three operations take **O(log n)** time, and finding min or max takes **O(1)**.
5. Used when you need the best and the worst item, for example in range queries and external sorting.

### Diagram: a min-max heap
```
 level 0 (min level)           8
 level 1 (max level)      71      41
 level 2 (min level)    10   31  16  25
```
The minimum is 8 at the root. The maximum is 71, the larger of the two children of the root.

*In short:* **DEPQ = delete min and delete max from one structure. Use a min-max heap, all operations O(log n).**

---

## 4.5 Leftist tree

### Why we need it
A heap is fast for insert and delete, but **joining (melding) two heaps** takes **O(n)** time. A **leftist tree** melds two priority queues in **O(log n)** time.

### Definition
A **leftist tree** is a **binary tree** in which **for every internal node, the shortest path from the node to a NULL (external) node on its left side is at least as long as on its right side**. This **shortest path length** is called **s(x)**, also called the **rank**.

- **s(x) = 0** for a NULL node.
- **s(x) = 1 + min( s(left), s(right) )** for every other node.
- **Leftist property:** **s(left child) >= s(right child)** at every node.

### Points
1. A leftist tree leans to the **left**, so its **right spine is short**, and the right spine has at most **log2(n + 1)** nodes.
2. All operations (insert, delete min, meld) are done using **meld on the right spine**, so each takes **O(log n)**.
3. A leftist tree is **not** necessarily a complete binary tree.
4. A **min leftist tree** also keeps **parent <= children**. A **max leftist tree** keeps **parent >= children**.
5. Two kinds are defined by how the shortest path is measured:
   - **HBLT** (height biased leftist tree): s is measured by **height**, the number of nodes on the shortest path to a NULL link.
   - **WBLT** (weight biased leftist tree): s is measured by **weight**, the **number of nodes** in the subtree. At every node, **weight(left) >= weight(right)**.

### C declaration
```c
struct leftist {
    int key;                    /* data */
    int shortest;               /* s value */
    struct leftist *left, *right;
};
```
Verified program: `programs/LeftistTree.c`.

*In short:* **Leftist tree = s(left) >= s(right) everywhere, so the right side is short and melding is O(log n).**

---

## 4.6 Melding two min leftist trees

### Algorithm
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
### Steps in words
1. Compare the **two roots**, the smaller one stays the root.
2. **Recursively meld** the right subtree of that root with the other tree.
3. After coming back up, **swap the children** at any node where s(left) < s(right).
4. Update s values on the way back.

### Insert and delete using meld
- **Insert x:** make a one-node tree and **meld** it with the tree.
- **Delete min:** remove the root and **meld its left and right subtrees**.

---

## 4.7 Worked example: Model paper Q.10(b), meld the two min leftist trees (verified)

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
### Working along the right spines
- Right spine of A: **2, 50**. Right spine of B: **5, 8**.
- Merge the two spines in sorted order: **2, 5, 8, 50**.
- The smaller root is 2, so 2 stays the root. 2's right subtree (rooted at 50) is melded with B (rooted at 5). Then 5 stays and its right subtree 8 melds with 50, then 8 stays and 50 is attached below it. On the way back up, any node with s(left) < s(right) has its children swapped.

### Result (verified by program; every node has s(left) >= s(right))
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

## 4.8 Worked example: Model paper Q.09(b), is the tree leftist?

**Method:** write **s(x)** at every node (leaf = 1, NULL = 0, s = 1 + min of children), then check **s(left) >= s(right)** at every node.

### Tree 1 (root 4)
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

### Tree 2 (root 1)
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

## 4.9 HBLT and WBLT with an example (June/July 2025 Makeup Q.9(c))

| HBLT (height biased) | WBLT (weight biased) |
|---|---|
| s = shortest path to a NULL (a **height-like** measure) | w = **number of nodes** in the subtree |
| Rule: **s(left) >= s(right)** | Rule: **w(left) >= w(right)** |
| Meld goes down the right spine, swaps on the way up | Meld can be done **top-down in one pass**, so it is faster |
| Right spine length at most log2(n + 1) | Same bound |

### Example
```
        10                   Weights:  w(10)=5
       /  \                            w(7) = 3,  w(12) = 1
      7    12                          at 10: w(left)=3 >= w(right)=1  ok
     / \                               at 7 : w(left)=1 >= w(right)=1  ok
    9   15
```
Both are valid leftist trees. HBLT checks the **height measure s**, WBLT checks the **node count w**.

---

## 4.10 Leftist tree versus heap
| Heap | Leftist tree |
|---|---|
| Complete binary tree, stored in an array | Any shape, stored with pointers |
| Meld two heaps in **O(n)** | Meld in **O(log n)** |
| Insert and delete **O(log n)** | Insert and delete **O(log n)** |
| No extra field | Extra field s (or w) per node |
