# BCS304 - June/July 2025 Makeup Exam
## Module 4: Trees, Binary Trees and Binary Search Trees

---

## Q.5 b) Traverse the given tree using inorder, preorder and postorder. Also write C functions. [8]

### 3.2 Recursive C functions

```c
struct node { int data; struct node *left, *right; };

void inorder(struct node *r) {
    if (r) { inorder(r->left); printf("%d ", r->data); inorder(r->right); }
}
void preorder(struct node *r) {
    if (r) { printf("%d ", r->data); preorder(r->left); preorder(r->right); }
}
void postorder(struct node *r) {
    if (r) { postorder(r->left); postorder(r->right); printf("%d ", r->data); }
}
```

#### Level order (needs a queue)
```c
void levelorder(struct node *r) {
    struct node *q[100]; int f = 0, b = 0;
    if (!r) return;
    q[b++] = r;
    while (f < b) {
        struct node *t = q[f++];
        printf("%d ", t->data);
        if (t->left)  q[b++] = t->left;
        if (t->right) q[b++] = t->right;
    }
}
```

#### Points
1. The base condition `if (r)` stops the recursion at a NULL pointer.
2. Only the **position of `printf`** changes between inorder, preorder and postorder.
3. Time is **O(n)** because each node is visited once.
4. Level order uses a **queue**, the other three use the **recursion stack**.

Verified by running `programs/TreeTraversals.c`.

### 3.4.1 Makeup 2025, Q.5(b): the tree is a chain A, B, C with C having D and E, E having F, and F having G on the right
```
        A
       /
      B
     /
    C
   / \
  D   E
     /
    F
     \
      G
```
| Traversal | Result |
|---|---|
| Inorder | D C F G E B A |
| Preorder | A B C D E F G |
| Postorder | D G F E C B A |

---

## Q.5 c) Advantages of threaded binary tree over binary tree. Construct threaded binary tree for A, B, C, D, E, F, G, H, I. [7]

### 4.3 Advantages over an ordinary binary tree

1. **Inorder traversal without recursion** and **without a stack**, so it is faster and uses no extra memory.
2. The **wasted NULL pointers are used**, so memory is better used.
3. **Predecessor and successor** of a node are found directly in O(1).
4. Traversal is simple: follow threads.
5. Faster searching along inorder.

**Disadvantage:** insertion and deletion are more complex because threads must be updated, and each node needs two extra flag bits.

*In short:* **Thread = NULL pointer reused to point to the inorder predecessor or successor. Gives stackless inorder traversal.**

### 4.5 Worked example 1: threaded tree for A, B, C, D, E, F, G, H, I

Elements are placed as a **complete binary tree in level order**:
```
                A
             /     \
            B       C
          /   \    /  \
         D     E  F    G
        / \
       H   I
```
(Level order: A, then B C, then D E F G, then H I, which become the two children of D, the first node of the last level.)

**Inorder of this tree: H D I B E A F C G**

#### Threads (computed from the inorder order above)
| Node | Left pointer | Right pointer |
|---|---|---|
| H | thread to **head** | thread to **D** |
| D | child H | child I |
| I | thread to **D** | thread to **B** |
| B | child D | child E |
| E | thread to **B** | thread to **A** |
| A | child B | child C |
| F | thread to **A** | thread to **C** |
| C | child F | child G |
| G | thread to **C** | thread to **head** |

#### Diagram (dotted arrows are threads)
```
                  head
                    |
                    A
               /        \
              B          C
            /   \       /  \
           D     E     F    G
          / \
         H   I

 threads:  H.left -> head     H.right -> D
           I.left -> D        I.right -> B
           E.left -> B        E.right -> A
           F.left -> A        F.right -> C
           G.left -> C        G.right -> head
```
Following the right threads and children gives the inorder sequence **H D I B E A F C G** with no stack.

---

## Q.6 b) Define Tree. Explain the representation of tree with an example. [6]

### 1.1 Tree

#### Definition
A tree is a non-linear data structure that stores data in a hierarchy. It is a finite set of one or more nodes with one special node called the **root**, and the remaining nodes divided into disjoint sets, each of which is itself a tree (called a **subtree**).

#### Points
1. A tree has exactly **one root** (the top node).
2. Every node except the root has exactly **one parent**.
3. A tree with `n` nodes has exactly **`n - 1` edges**.
4. There is **no cycle** in a tree. There is only one path between any two nodes.
5. It is used for file systems, expression evaluation, searching and databases.
6. It is non-linear because one node can have many children, not just one next node.

#### Diagram
```
              A            <- root, level 1
           /  |  \
          B   C   D        <- level 2
         / \      |
        E   F     G        <- level 3 (E, F, G are leaves)
```

### 2.4 Representation of a general tree (non-binary)

A general tree node can have many children, so it cannot use fixed left and right pointers.

#### Method: left child - right sibling
1. **Left pointer** of a node points to its **first (leftmost) child**.
2. **Right pointer** of a node points to its **next sibling**.
This turns **any tree into a binary tree** (see forests in the next file).

#### Example
```
        A                          A
      / | \                       /
     B  C  D     becomes         B
    / \                         / \
   E   F                       E   C
                                \    \
                                 F    D
```
(Left = first child, right = next sibling.)

*In short:* **General tree stored as left child, right sibling = a binary tree.**

---

## Q.6 c) Define (i) Complete binary tree (ii) Height of a tree (iii) Full binary tree. [6]

### 1.2 Tree terminology (learn these six first)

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

### 1.4 Kinds of binary trees

#### Skewed binary tree
All nodes have only a left child (left skewed) or only a right child (right skewed).
```
 A              A
  \            /
   B          B
    \        /
     C      C
 right skewed   left skewed
```

#### Full binary tree
A binary tree of height `k` that has exactly **2^k - 1** nodes, so every level is completely filled.
```
          A
        /   \
       B     C
      / \   / \
     D   E F   G        height 3, 7 nodes = 2^3 - 1
```
Every node has either 0 or 2 children, and all leaves are at the same level.

#### Complete binary tree
A binary tree in which **all levels are completely filled except possibly the last**, and the last level is filled **from left to right** with no gaps.
```
          A
        /   \
       B     C
      / \   /
     D   E F           complete: last level filled left to right
```

#### Difference table

| Full binary tree | Complete binary tree |
|---|---|
| Every level is completely filled | All levels full except the last |
| Has exactly 2^k - 1 nodes | Can have any number of nodes from 2^(k-1) to 2^k - 1 |
| Every node has 0 or 2 children | A node can have only a left child |
| Every full binary tree is complete | A complete tree need not be full |

*In short:* **Full = every level filled. Complete = filled left to right, last level may be partial.**

---

## Q.7 a) Write an iterative C function for BST: (i) search a key (ii) insert a node. [10]

### 5.2 Searching

#### Idea
Start at the root. If the key equals the node, found. If smaller, go left. If bigger, go right. If you reach NULL, not found.

#### Recursive search
```c
struct node* search(struct node *r, int key) {
    if (r == NULL || r->data == key) return r;
    if (key < r->data) return search(r->left, key);
    return search(r->right, key);
}
```

#### Iterative search
```c
struct node* isearch(struct node *r, int key) {
    while (r) {
        if (key == r->data) return r;
        r = (key < r->data) ? r->left : r->right;
    }
    return NULL;
}
```
Time: **O(h)**. The iterative version avoids recursion and uses no stack.

### 5.3 Insertion

#### Idea
Search for the key. When you reach a NULL position, insert the new node there. A new key is **always inserted as a leaf**.

#### Recursive insert
```c
struct node* insert(struct node *r, int x) {
    if (r == NULL) return newNode(x);
    if (x < r->data)      r->left  = insert(r->left, x);
    else if (x > r->data) r->right = insert(r->right, x);
    return r;
}
```

#### Iterative insert (asked in the Makeup paper)
```c
struct node* iinsert(struct node *root, int x) {
    struct node *n = newNode(x), *p = NULL, *t = root;
    while (t) {
        p = t;
        if (x == t->data) { free(n); return root; }   /* duplicate */
        t = (x < t->data) ? t->left : t->right;
    }
    if (!p) return n;                                  /* empty tree */
    if (x < p->data) p->left = n; else p->right = n;
    return root;
}
```

---

## Q.7 b) Convert the forest into a binary tree and perform inorder, preorder and postorder. [10]

### 6.2 Transforming a forest into a binary tree

#### Rule (left child, right sibling)
1. Make the **first (leftmost) child** of a node its **left child**.
2. Make the **next sibling** of a node its **right child**.
3. The **roots of the different trees** of the forest are also treated as **siblings**, so link them with right pointers.
4. The root of the first tree becomes the root of the binary tree.

#### Algorithm in words
1. Take the first tree, convert it with the rule above.
2. Take the second tree, convert it, and attach its root as the **right child of the first root**.
3. Repeat for every tree.

### 6.4 Worked example 2: Makeup paper Q.7(b)

Tree (a forest of one tree): A has children B, C, D. C has children e, f, g. g has children h, i.
```
          A
        / | \
       B  C  D
        / | \
       e  f  g
            / \
           h   i
```
#### Binary tree
| Node | Left (first child) | Right (next sibling) |
|---|---|---|
| A | B | none |
| B | none | C |
| C | e | D |
| e | none | f |
| f | none | g |
| g | h | none |
| h | none | i |
| i | none | none |
| D | none | none |

```
            A
           /
          B
           \
            C
           / \
          e    D
           \
            f
             \
              g
             /
            h
             \
              i
```
| Traversal | Result |
|---|---|
| Inorder | B e f h i g C D A |
| Preorder | A B C e f g h i D |
| Postorder | i h g f e D C B A |

*In short:* **First child goes left, next sibling goes right, and the roots of the trees are siblings of each other.**

---

## Q.8 a) Define selection tree. Construct the first 4 winners from the given runs. [10]

### 6.5 Selection trees

#### Definition
A **selection tree** (tournament tree) is a **complete binary tree** in which each **internal node stores the winner** of the two nodes below it. It is used to **merge many sorted sequences (runs)** or to pick the smallest (or largest) of k items quickly.

#### Points
1. The **leaves** are the current front elements of the k **runs** (sorted sequences).
2. **Winner tree:** each internal node holds the **winner** (smaller key for a min tree) of its two children, so the **root holds the overall winner**.
3. **Loser tree:** each internal node holds the **loser** of the match, and the overall winner is stored above the root. It makes **re-playing after a replacement faster** because only one comparison per level against the stored loser is needed.
4. After the winner is removed, the next element of **that run** takes its place and **only the path from that leaf to the root** is replayed, which takes **O(log k)** time.
5. To merge k runs with n elements in total, the time is **O(n log k)**.
6. Used for **external sorting** (merging sorted runs from disk) and for finding the next smallest item.

#### Two types
| Winner tree | Loser tree |
|---|---|
| Internal node stores the winner | Internal node stores the loser |
| Overall winner is at the root | Overall winner is kept separately above the root |
| Replay needs the sibling's value | Replay compares with the stored loser, so fewer accesses |

#### Example: min winner tree with 4 runs
Runs: R1 = 3, 9, 15 R2 = 5, 8 R3 = 4, 6 R4 = 7, 12
```
Leaves (front of each run):  3   5   4   7
Level 1 winners:           3 (R1 vs R2)   4 (R3 vs R4)
Root winner:                      3
```
- Output **3** (from R1). R1's next element 9 replaces it. Replay the path: 9 vs 5 gives 5, then 5 vs 4 gives 4. New winner = **4**.
- Output **4**, next of R3 is 6. 6 vs 7 gives 6, then 5 vs 6 gives **5**.
- Output order: 3, 4, 5, 6, 7, 8, ...

### 6.6 Worked numerical: first winners (verified)

#### Makeup 2025, Q.8(a): first 4 winners
The table has **3 rows and 8 columns**. **Each column is one run** (sorted from top to bottom).

| Run | R1 | R2 | R3 | R4 | R5 | R6 | R7 | R8 |
|---|---|---|---|---|---|---|---|---|
| top | 5 | 9 | 18 | 8 | 90 | 9 | 7 | 8 |
| middle | 14 | 13 | 19 | 11 | 95 | 17 | 13 | 10 |
| bottom | 24 | 16 | 20 | 15 | 98 | 19 | 14 | 15 |

Front elements: 5, 9, 18, 8, 90, 9, 7, 8.
| Winner no. | Winner | From run | Next element enters |
|---|---|---|---|
| 1 | **5** | R1 | 14 |
| 2 | **7** | R7 | 13 |
| 3 | **8** | R4 | 11 |
| 4 | **8** | R8 | 10 |

**First four winners: 5, 7, 8, 8.**

#### Model paper Q.07(c): first 5 winners (min winner tree)
Runs (columns): R1 = 10, 15, 16 R2 = 9, 20, 38 R3 = 20, 20, 30 R4 = 6, 15, 25, 28 R5 = 8, 15, 50 R6 = 9, 11, 16 R7 = 90, 95, 99 R8 = 17, 18, 20

| Winner no. | Winner | From run |
|---|---|---|
| 1 | **6** | R4 |
| 2 | **8** | R5 |
| 3 | **9** | R2 |
| 4 | **9** | R6 |
| 5 | **10** | R1 |

**First five winners: 6, 8, 9, 9, 10.**

---
