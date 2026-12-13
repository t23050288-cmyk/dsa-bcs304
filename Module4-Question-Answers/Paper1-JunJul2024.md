# BCS304 - June/July 2024 Exam
## Module 4: Trees, Binary Trees and Binary Search Trees

---

## Q.6 a) What is a tree? With suitable example, define (i) complete binary tree (ii) degree of the tree (iii) level of a node. [7]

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

## Q.6 b) List and explain representation of a binary tree. [7]

### 2.1 Two ways to store a binary tree

1. **Array (sequential) representation**
2. **Linked representation**

*In short:* **Array = by position formula. Linked = by pointers.**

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

## Q.6 c) Explain In-threaded binary tree. [6]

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

---

## Q.7 a) For the given data, draw a binary search tree: 100, 85, 45, 55, 110, 20, 70, 65. [7]

> Insert the keys one by one in the given order. Result below is verified by code.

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

### 5.6.2 Example 2: 100, 85, 45, 55, 110, 20, 70, 65 (June/July 2024, Q.7(a))
```
              100
             /    \
           85      110
          /
        45
       /  \
     20    55
             \
              70
             /
           65
```
Inorder: 20 45 55 65 70 85 100 110. Preorder: 100 85 45 20 55 70 65 110. Postorder: 20 65 70 55 45 85 110 100.

---

## Q.7 b) List and explain the common operations of binary search tree. [7]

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

### 5.4 Deletion (three cases)

| Case | Action |
|---|---|
| **1. Leaf node** | Simply remove it, set parent's pointer to NULL |
| **2. One child** | Replace the node by its only child |
| **3. Two children** | Replace the node's value with its **inorder successor** (smallest in the right subtree), then delete that successor |

```c
struct node* minNode(struct node *r) { while (r->left) r = r->left; return r; }

struct node* delete(struct node *r, int key) {
    struct node *t;
    if (r == NULL) return NULL;
    if (key < r->data)      r->left  = delete(r->left, key);
    else if (key > r->data) r->right = delete(r->right, key);
    else {
        if (r->left == NULL)  { t = r->right; free(r); return t; }
        if (r->right == NULL) { t = r->left;  free(r); return t; }
        t = minNode(r->right);
        r->data  = t->data;
        r->right = delete(r->right, t->data);
    }
    return r;
}
```
(You can also use the **inorder predecessor**, the largest in the left subtree.)

Complete program with all operations: `programs/BST.c` (compiled and run, output checked).

### 5.5 Common operations of a BST (one-line list)
1. **Search** a key.
2. **Insert** a key.
3. **Delete** a key.
4. **Find minimum** (leftmost) and **maximum** (rightmost).
5. **Traversals** (inorder gives sorted order).
6. **Height** of the tree and **count** of nodes.

---

## Q.7 c) Explain about forests. [6]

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
