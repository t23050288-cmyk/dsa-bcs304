# BCS304 - Model Question Paper I (2023-24 CBCS Scheme)
## Module 4: Trees, Binary Trees and Binary Search Trees

---

## Q.05 a) Write recursive C functions for inorder, preorder and postorder traversals of a binary tree. Also find all the traversals for the given tree. [8]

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

### 3.3 Worked example (this is how to write it in the exam)

Tree used in the Model paper (Q.05a):
```
              A
           /     \
          B       C
         / \     / \
        D   E   F   G
           / \
          H   I
```
| Traversal | Result |
|---|---|
| **Inorder** (L D R) | **D B H E I A F C G** |
| **Preorder** (D L R) | **A B D E H I C F G** |
| **Postorder** (L R D) | **D H I E B F G C A** |
| **Level order** | **A B C D E F G H I** |

#### How to get it, step by step (inorder)
1. Go to the leftmost node: D. Visit D.
2. Back to B. Visit B.
3. Go right of B: E. First E's left subtree: H. Visit H, then E, then I.
4. Back to A. Visit A.
5. Go right of A: C. Left of C is F. Visit F, then C, then G.

Result: D B H E I A F C G.

---

## Q.06 b) Define Binary tree. Explain the representation of a binary tree with a suitable example. [6]

### 1.3 Binary tree

#### Definition
A binary tree is a tree in which **every node has at most two children**, called the **left child** and the **right child**. It may also be empty.

#### Points
1. Maximum degree of any node is 2.
2. The left and right subtrees are **different**: a left child is not the same as a right child.
3. A binary tree can be empty (no node at all).
4. Maximum number of nodes at level `i` is **2^(i-1)**.
5. Maximum number of nodes in a binary tree of height (depth) `k` is **2^k - 1**.
6. For any non-empty binary tree: **n0 = n2 + 1**, where n0 = number of leaves and n2 = number of nodes with two children.
7. A binary tree with `n` nodes has **n - 1 edges**.

#### Diagram
```
          10
         /  \
        20   30
       /  \     \
     40   50     60
```
Root = 10. Leaves = 40, 50, 60. n0 = 3, n2 = 2, so n0 = n2 + 1 is true.

*In short:* **Binary tree = at most 2 children, max nodes at level i is 2^(i-1), max nodes of height k is 2^k - 1, leaves = two-child nodes + 1.**

### 2.2 Array representation

#### Definition
A binary tree is stored in a one-dimensional array. Nodes are placed **level by level, left to right**. Position of each node is found with a formula, so no pointer is needed.

#### Points (use index starting at 1)
1. Root is stored at index **1**.
2. For a node at index `i`:
   - **Left child** is at index `2i`
   - **Right child** is at index `2i + 1`
   - **Parent** is at index `i / 2` (integer division)
3. If a child is absent, that array position is **left empty (NULL)**.
4. An array of size **2^k - 1** is needed for a tree of height `k`.
5. It wastes a lot of memory for **skewed** trees but is perfect for **complete** binary trees.
6. Insertion and deletion are costly because nodes may need to move.

#### Example and diagram
```
          A
        /   \
       B     C
      / \     \
     D   E     G
```
```
index :  1    2    3    4    5    6    7
data  : [A]  [B]  [C]  [D]  [E]  [ ]  [G]
```
- Left of B (index 2) = index 4 = D. Right of B = index 5 = E.
- C (index 3) has no left child, so index 6 is empty. Right of C = index 7 = G.

#### Advantages and disadvantages
| Advantage | Disadvantage |
|---|---|
| Very simple, no pointers needed | Wastes memory for skewed or sparse trees |
| Any node is found directly by formula | Size must be fixed in advance |
| Parent is found easily (i/2) | Insertion and deletion are slow |

*In short:* **Left = 2i, right = 2i+1, parent = i/2. Good for complete trees, bad for skewed trees.**

### 2.3 Linked representation

#### Definition
Each node is a structure with **three fields**: the data, a pointer to the left child and a pointer to the right child. Missing children are `NULL`.

#### Node structure
```c
struct node {
    int data;
    struct node *left;
    struct node *right;
};
```
```
   +------+------+-------+
   | left | data | right |
   +------+------+-------+
```

#### Points
1. Memory is taken **only when needed** (using `malloc`), so no waste.
2. The tree is accessed through a pointer to the **root**.
3. Insertion and deletion are easy, just change pointers.
4. Each node needs two extra pointers (more memory per node).
5. Finding the **parent** of a node is hard (no parent pointer).
6. A tree with `n` nodes has `2n` pointer fields, of which `n + 1` are NULL.

#### Example and diagram (same tree)
```
            [ A ]
           /     \
        [B]       [C]
        / \         \
     [D]  [E]       [G]
```
```
node A : left -> B,  right -> C
node B : left -> D,  right -> E
node C : left -> NULL, right -> G
node D, E, G : left -> NULL, right -> NULL
```

#### Create a node (C function)
```c
struct node* newNode(int x) {
    struct node *n = (struct node*)malloc(sizeof(struct node));
    n->data = x;
    n->left = n->right = NULL;
    return n;
}
```

#### Difference table
| Array representation | Linked representation |
|---|---|
| Uses formulas 2i, 2i+1 | Uses left and right pointers |
| Fixed size, wastes memory | Dynamic, no waste |
| Hard to insert or delete | Easy to insert or delete |
| Good for complete binary trees | Good for any tree |
| Parent easy to find | Parent hard to find |

*In short:* **Linked representation = node with data, left, right. Dynamic and flexible, but parent is hard to find.**

---

## Q.06 c) Define the Threaded binary tree. Construct threaded binary tree for A, B, C, D, E, F, G, H, I. [6]

### 4.2 Definition

A **threaded binary tree** is a binary tree in which the **NULL pointers are replaced by pointers (called threads) to other nodes**, so that the tree can be traversed **without recursion or a stack**.

#### Points
1. Rule for **in-threaded** binary tree (threads follow **inorder**):
   - If a node's **left child is NULL**, its left pointer points to its **inorder predecessor**.
   - If a node's **right child is NULL**, its right pointer points to its **inorder successor**.
2. We need to tell a **real child pointer** from a **thread**, so each node gets **two extra flag bits**: `leftThread` and `rightThread` (1 = thread, 0 = real child).
3. A **head node** is added. The leftmost node's left thread and the rightmost node's right thread point to the head node.
4. In-threaded = threads based on inorder. (Pre-threaded and post-threaded also exist but inorder is the one asked in exams.)

#### Node structure
```c
struct tnode {
    int  data;
    struct tnode *left, *right;
    int  leftThread, rightThread;   /* 1 means thread, 0 means child */
};
```
```
   +----------+------+------+-------+-----------+
   | leftThr  | left | data | right | rightThr  |
   +----------+------+------+-------+-----------+
```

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

## Q.07 b) Construct a binary tree from the post-order and in-order sequence: In-order GDHBAEICF, Post-order GHDBIEFCA. [6]

### 3.6 Construct a binary tree from two traversals

#### Rule
1. **Postorder: the LAST element is the root.** (For preorder, the first element is the root.)
2. Find that root in the **inorder** list. Everything to its **left** is the left subtree, everything to its **right** is the right subtree.
3. Repeat for each part.

#### Model paper Q.07(b)
- Inorder: **G D H B A E I C F**
- Postorder: **G H D B I E F C A**

| Step | Root | Left part (inorder) | Right part (inorder) |
|---|---|---|---|
| 1 | **A** (last of postorder) | G D H B | E I C F |
| 2 | Left: postorder G H D B, root **B** | G D H | (empty) |
| 3 | Root **D** (last of G H D) | G | H |
| 4 | Right of A: postorder I E F C, root **C** | E I | F |
| 5 | Root **E** (last of I E) | (empty) | I |

#### Resulting tree
```
              A
            /   \
           B     C
          /     / \
         D     E   F
        / \     \
       G   H     I
```
Check: preorder of this tree = A B D G H C E I F. Inorder = G D H B A E I C F. Postorder = G H D B I E F C A. All match the given sequences.

*In short:* **Postorder gives the root (last), inorder splits left and right. Repeat.**

---

## Q.07 c) Define selection tree. Construct min winner tree for the given runs. Find the first 5 winners. [6]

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

## Q.08 a) Define Binary Search tree. Construct a BST for 100, 85, 45, 55, 120, 20, 70, 90, 115, 65, 130, 145. Traverse using inorder, preorder, postorder. Write recursive C functions. [8]

### 5.1 Definition

A **binary search tree (BST)** is a binary tree that is either empty or in which **every node satisfies**:
1. All keys in the **left subtree are smaller** than the node's key.
2. All keys in the **right subtree are greater** than the node's key.
3. The left and right subtrees are themselves binary search trees.

#### Points
1. All keys in a BST are **distinct** (duplicates are not stored).
2. **Inorder traversal of a BST gives the keys in sorted (ascending) order.** This is the most asked fact.
3. Smallest key = the leftmost node. Largest key = the rightmost node.
4. Search, insert and delete take **O(h)** time where h is the height. Best case h = log n, worst case (skewed tree) h = n.

#### Node structure
```c
struct node {
    int data;
    struct node *left, *right;
};
```

*In short:* **BST = left smaller, right bigger. Inorder is sorted.**

### 5.6.1 Example 1: 100, 85, 45, 55, 120, 20, 70, 90, 115, 65, 130, 145
(Dec 2024 Q.7(b), Model Q.08(a))
```
                    100
                  /     \
                85       120
               /  \      /  \
             45    90  115  130
            /  \               \
          20    55              145
                  \
                   70
                  /
                65
```
| Traversal | Result |
|---|---|
| **Inorder** | 20 45 55 65 70 85 90 100 115 120 130 145 (sorted) |
| **Preorder** | 100 85 45 20 55 70 65 90 120 115 130 145 |
| **Postorder** | 20 65 70 55 45 90 85 115 145 130 120 100 |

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

---

## Q.08 b) Define Forest. Transform the given forest into a binary tree and traverse using inorder, preorder and postorder. [6]

### 6.1 Forest

#### Definition
A **forest** is a **set of zero or more disjoint trees**. If we remove the root of a tree, the subtrees that are left form a forest.

```
   Forest of 2 trees:

        A               X
       / \             / \
      B   C           Y   Z
```

### 6.3 Worked example 1: Model paper Q.08(b)

Forest (two trees):
```
        B                    C
      / | \                 / \
     D  E  F               G   H
       / \                 |
      I   J                K
```
#### Step by step
- Tree 1: B's first child is D (left). D's next sibling is E (D right), E's next sibling is F (E right). E's first child is I (E left), I's next sibling is J (I right).
- Tree 2: C's first child is G (left). G's next sibling is H (G right). G's first child is K (G left).
- Join: root C becomes the **right child of B**.

#### Resulting binary tree
Exact links (this is what to write):
| Node | Left (first child) | Right (next sibling) |
|---|---|---|
| B | D | C |
| D | none | E |
| E | I | F |
| I | none | J |
| J | none | none |
| F | none | none |
| C | G | none |
| G | K | H |
| K | none | none |
| H | none | none |

```
                 B
               /   \
             D       C
              \     /
               E   G
              / \  / \
             I   F K  H
              \
               J
```

#### Traversals of the resulting binary tree (verified)
| Traversal | Result |
|---|---|
| **Inorder** | D I J E F B K G H C |
| **Preorder** | B D E I J F C G K H |
| **Postorder** | J I F E D K H G C B |

---

## Q.08 c) Define the disjoint set. Weighted union on union(0,1), union(2,3), union(4,5), union(6,7), union(0,2), union(4,6), union(0,4). Process simple find and collapsing find on eight finds and compare. [6]

### 6.7 Disjoint sets and the union-find idea

#### Definition
**Disjoint sets** are sets with **no element in common**. The two main operations are:
1. **Union(i, j)**: merge the two sets that contain i and j.
2. **Find(i)**: find which set element i belongs to (returns the **root** of its tree).

#### Representation (linked list of trees)
Each set is a **tree**. Each element stores only its **parent** in an array. A **root** points to itself (or stores a negative size).

#### Weighted union rule
When merging two trees, make the **smaller tree a child of the larger tree** (compare the number of nodes). This keeps the trees short, the height is at most **log2 n + 1**.

#### Simple find
Follow parent links up to the root. Time = depth of the element.

#### Collapsing find
After finding the root, **make every node on the path point straight to the root**. Later finds are then faster.

```c
int find(int i)                    /* simple find */
{ while (parent[i] != i) i = parent[i]; return i; }

int collapsingFind(int i) {        /* collapsing find */
    int root = i, t;
    while (parent[root] != root) root = parent[root];
    while (i != root) { t = parent[i]; parent[i] = root; i = t; }
    return root;
}
void weightedUnion(int i, int j) {
    int ri = find(i), rj = find(j);
    if (ri == rj) return;
    if (size[ri] < size[rj]) { parent[ri] = rj; size[rj] += size[ri]; }
    else                      { parent[rj] = ri; size[ri] += size[rj]; }
}
```

### 6.8 Worked numerical: Model paper Q.08(c) (verified)

Elements 0 to 7. Unions: (0,1), (2,3), (4,5), (6,7), (0,2), (4,6), (0,4). Ties go to the first set's root.

| After | Parent array (index 0 to 7) |
|---|---|
| start | 0 1 2 3 4 5 6 7 |
| union(0,1) | 0 0 2 3 4 5 6 7 |
| union(2,3) | 0 0 2 2 4 5 6 7 |
| union(4,5) | 0 0 2 2 4 4 6 7 |
| union(6,7) | 0 0 2 2 4 4 6 6 |
| union(0,2) | 0 0 0 2 4 4 6 6 |
| union(4,6) | 0 0 0 2 4 4 4 6 |
| union(0,4) | 0 0 0 2 0 4 4 6 |

#### Final tree (root 0)
```
               0
           /   |   \
          1    2    4
               |   / \
               3  5    6
                       |
                       7
```
#### Finds on all 8 elements (number of links followed)
| Element | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | Total |
|---|---|---|---|---|---|---|---|---|---|
| Simple find (links) | 0 | 1 | 1 | 2 | 1 | 2 | 2 | 3 | **12** |

- **Simple find:** 12 links for the 8 finds, and it stays 12 every time the 8 finds are repeated.
- **Collapsing find:** the first round of 8 finds follows **11** links, and then every element points directly to root 0 (parent array 0 0 0 0 0 0 0 0). A second round of 8 finds follows only **7** links (one each for the 7 non-root elements).

**Conclusion:** both find the same roots, but **collapsing find is more efficient** because it flattens the tree, so repeated finds are faster.

*In short:* **Union by weight keeps trees short, collapsing find flattens them, so collapsing find is the more efficient.**

---
