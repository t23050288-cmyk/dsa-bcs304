# 2. Representation of Binary Trees (Array and Linked)

Covers: "Discuss how binary trees are represented using array and linked list", "List and explain representation of a binary tree", "Different types of binary tree representation", "Define tree, explain representation of tree".

---

## 2.1 Two ways to store a binary tree

1. **Array (sequential) representation**
2. **Linked representation**

*In short:* **Array = by position formula. Linked = by pointers.**

---

## 2.2 Array representation

### Definition
A binary tree is stored in a one-dimensional array. Nodes are placed **level by level, left to right**. Position of each node is found with a formula, so no pointer is needed.

### Points (use index starting at 1)
1. Root is stored at index **1**.
2. For a node at index `i`:
   - **Left child** is at index `2i`
   - **Right child** is at index `2i + 1`
   - **Parent** is at index `i / 2` (integer division)
3. If a child is absent, that array position is **left empty (NULL)**.
4. An array of size **2^k - 1** is needed for a tree of height `k`.
5. It wastes a lot of memory for **skewed** trees but is perfect for **complete** binary trees.
6. Insertion and deletion are costly because nodes may need to move.

### Example and diagram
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

### Advantages and disadvantages
| Advantage | Disadvantage |
|---|---|
| Very simple, no pointers needed | Wastes memory for skewed or sparse trees |
| Any node is found directly by formula | Size must be fixed in advance |
| Parent is found easily (i/2) | Insertion and deletion are slow |

*In short:* **Left = 2i, right = 2i+1, parent = i/2. Good for complete trees, bad for skewed trees.**

---

## 2.3 Linked representation

### Definition
Each node is a structure with **three fields**: the data, a pointer to the left child and a pointer to the right child. Missing children are `NULL`.

### Node structure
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

### Points
1. Memory is taken **only when needed** (using `malloc`), so no waste.
2. The tree is accessed through a pointer to the **root**.
3. Insertion and deletion are easy, just change pointers.
4. Each node needs two extra pointers (more memory per node).
5. Finding the **parent** of a node is hard (no parent pointer).
6. A tree with `n` nodes has `2n` pointer fields, of which `n + 1` are NULL.

### Example and diagram (same tree)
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

### Create a node (C function)
```c
struct node* newNode(int x) {
    struct node *n = (struct node*)malloc(sizeof(struct node));
    n->data = x;
    n->left = n->right = NULL;
    return n;
}
```

### Difference table
| Array representation | Linked representation |
|---|---|
| Uses formulas 2i, 2i+1 | Uses left and right pointers |
| Fixed size, wastes memory | Dynamic, no waste |
| Hard to insert or delete | Easy to insert or delete |
| Good for complete binary trees | Good for any tree |
| Parent easy to find | Parent hard to find |

*In short:* **Linked representation = node with data, left, right. Dynamic and flexible, but parent is hard to find.**

---

## 2.4 Representation of a general tree (non-binary)

A general tree node can have many children, so it cannot use fixed left and right pointers.

### Method: left child - right sibling
1. **Left pointer** of a node points to its **first (leftmost) child**.
2. **Right pointer** of a node points to its **next sibling**.
This turns **any tree into a binary tree** (see forests in the next file).

### Example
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
