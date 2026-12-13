# BCS304 - Dec 2024/Jan 2025 Exam
## Module 4: Trees, Binary Trees and Binary Search Trees

---

## Q.5 a) Discuss how binary trees are represented using (i) Array (ii) Linked list. [6]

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

## Q.5 b) Define Threaded binary tree. Discuss In-threaded binary tree. [6]

### 4.1 Why we need it

In a linked binary tree with `n` nodes there are **2n** pointer fields, but only **n - 1** of them are used. So **n + 1 pointers are NULL**, which is wasted space. Threaded trees use these NULL pointers to store useful links.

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

### 4.3 Advantages over an ordinary binary tree

1. **Inorder traversal without recursion** and **without a stack**, so it is faster and uses no extra memory.
2. The **wasted NULL pointers are used**, so memory is better used.
3. **Predecessor and successor** of a node are found directly in O(1).
4. Traversal is simple: follow threads.
5. Faster searching along inorder.

**Disadvantage:** insertion and deletion are more complex because threads must be updated, and each node needs two extra flag bits.

*In short:* **Thread = NULL pointer reused to point to the inorder predecessor or successor. Gives stackless inorder traversal.**

### 4.4 Inorder traversal of an in-threaded tree (no stack)

```c
struct tnode* insucc(struct tnode *t) {          /* inorder successor */
    struct tnode *s = t->right;
    if (!t->rightThread)
        while (!s->leftThread) s = s->left;      /* go to leftmost of right subtree */
    return s;
}
void tinorder(struct tnode *head) {
    struct tnode *t = head;
    for (;;) {
        t = insucc(t);
        if (t == head) break;
        printf("%d ", t->data);
    }
}
```

---

## Q.6 a) Discuss inorder, preorder, postorder and level order traversal with suitable function for each. [8]

### 3.1 Traversal

#### Definition
Traversal means **visiting every node of the tree exactly once** in a particular order. A binary tree has three parts: **L** (left subtree), **D** (data or root) and **R** (right subtree).

#### The four traversals
| Traversal | Order | Memory trick |
|---|---|---|
| **Inorder** | Left, Data, Right | Data **in** the middle |
| **Preorder** | Data, Left, Right | Data **pre** (before) children |
| **Postorder** | Left, Right, Data | Data **post** (after) children |
| **Level order** | Level by level, left to right (uses a queue) | Top to bottom |

*In short:* **In = LDR, Pre = DLR, Post = LRD, Level = row by row.**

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

## Q.6 b) Define the threaded binary tree. Construct threaded binary tree for A, B, C, D, E, F, G, H, I. [6]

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

## Q.7 a) Define forest. Transform the forest into a binary tree and traverse using inorder, preorder and postorder. [8]

### 6.1 Forest

#### Definition
A **forest** is a **set of zero or more disjoint trees**. If we remove the root of a tree, the subtrees that are left form a forest.

```
   Forest of 2 trees:

        A               X
       / \             / \
      B   C           Y   Z
```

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

## Q.7 b) Define binary search tree. Construct a BST for 100, 85, 45, 55, 120, 20, 70, 90, 115, 65, 130, 145. [6]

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

---

## Q.7 c) Discuss selection tree with an example. [6]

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

---
