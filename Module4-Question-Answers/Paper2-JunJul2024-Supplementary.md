# BCS304 - June/July 2024 Supplementary Exam
## Module 4: Trees, Binary Trees and Binary Search Trees

---

## Q.6 a) Define Tree with any six tree terminology. [6]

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

---

## Q.6 b) Write the function for copying and testing of binary tree. [6]

### 3.7 Copying and testing equality of binary trees

#### Copy a binary tree
```c
struct node* copy(struct node *r) {
    struct node *t;
    if (r) {
        t = (struct node*)malloc(sizeof(struct node));
        t->left  = copy(r->left);
        t->right = copy(r->right);
        t->data  = r->data;
        return t;
    }
    return NULL;
}
```

#### Test whether two binary trees are equal
```c
int equal(struct node *a, struct node *b) {
    return ( !a && !b ) ||
           ( a && b && a->data == b->data &&
             equal(a->left, b->left) && equal(a->right, b->right) );
}
```

#### Points
1. `copy` uses **postorder**: copy the left, copy the right, then fill the data.
2. `equal` returns 1 only if both trees are empty, or both roots match and both subtrees are equal.
3. Both visit each node once, so time is **O(n)**.

---

## Q.6 c) Draw a binary tree and find the binary tree traversals for the expression 3 + 4 * (7 - 6) / 4 + 3. [8]

### 3.5 Traversal of an expression tree

Expression: **3 + 4 * (7 - 6) / 4 + 3** (June/July 2024 Supplementary, Q.6c)

#### Step 1: respect precedence
`*` and `/` come before `+`. Brackets come first. Evaluate left to right for equal precedence:
`3 + ((4 * (7 - 6)) / 4) + 3`

#### Step 2: the tree
```
                    +
                  /   \
                 +     3
               /   \
              3     /
                  /   \
                 *     4
               /   \
              4     -
                  /   \
                 7     6
```

#### Step 3: traversals
| Traversal | Result | Meaning |
|---|---|---|
| **Inorder** | 3 + 4 * ( 7 - 6 ) / 4 + 3 | Infix (put the brackets back) |
| **Preorder** | + + 3 / * 4 - 7 6 4 3 | **Prefix** expression |
| **Postorder** | 3 4 7 6 - * 4 / + 3 + | **Postfix** expression |

Value check: 7 - 6 = 1, 4 * 1 = 4, 4 / 4 = 1, 3 + 1 = 4, 4 + 3 = **7**.

*In short:* **Inorder of expression tree = infix, preorder = prefix, postorder = postfix.**

---

## Q.7 a) Construct a binary search tree for 14, 15, 4, 9, 7, 18, 3, 5, 16, 20. Also perform inorder, preorder and postorder traversals. [8]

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

### 5.6.3 Example 3: 14, 15, 4, 9, 7, 18, 3, 5, 16, 20 (June/July 2024 Supplementary, Q.7(a))
```
                14
              /    \
            4        15
           / \         \
          3    9        18
              /        /  \
             7       16    20
            /
           5
```
| Traversal | Result |
|---|---|
| Inorder | 3 4 5 7 9 14 15 16 18 20 |
| Preorder | 14 4 3 9 7 5 15 18 16 20 |
| Postorder | 3 5 7 9 4 16 20 18 15 14 |

---

## Q.7 b) Build a linked list representation of disjoint sets in detail. [6]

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

---

## Q.7 c) Simplify recursive search algorithm for a binary search tree. [6]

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

---
