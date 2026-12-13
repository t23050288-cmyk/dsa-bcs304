# 5. Binary Search Trees (BST)

Covers: "Define BST, construct BST for given keys", "operations on BST: search, insertion, deletion", "write a function to insert and recursively search", "iterative search and insert", "simplify recursive search", "counting binary trees".

---

## 5.1 Definition

A **binary search tree (BST)** is a binary tree that is either empty or in which **every node satisfies**:
1. All keys in the **left subtree are smaller** than the node's key.
2. All keys in the **right subtree are greater** than the node's key.
3. The left and right subtrees are themselves binary search trees.

### Points
1. All keys in a BST are **distinct** (duplicates are not stored).
2. **Inorder traversal of a BST gives the keys in sorted (ascending) order.** This is the most asked fact.
3. Smallest key = the leftmost node. Largest key = the rightmost node.
4. Search, insert and delete take **O(h)** time where h is the height. Best case h = log n, worst case (skewed tree) h = n.

### Node structure
```c
struct node {
    int data;
    struct node *left, *right;
};
```

*In short:* **BST = left smaller, right bigger. Inorder is sorted.**

---

## 5.2 Searching

### Idea
Start at the root. If the key equals the node, found. If smaller, go left. If bigger, go right. If you reach NULL, not found.

### Recursive search
```c
struct node* search(struct node *r, int key) {
    if (r == NULL || r->data == key) return r;
    if (key < r->data) return search(r->left, key);
    return search(r->right, key);
}
```

### Iterative search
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

## 5.3 Insertion

### Idea
Search for the key. When you reach a NULL position, insert the new node there. A new key is **always inserted as a leaf**.

### Recursive insert
```c
struct node* insert(struct node *r, int x) {
    if (r == NULL) return newNode(x);
    if (x < r->data)      r->left  = insert(r->left, x);
    else if (x > r->data) r->right = insert(r->right, x);
    return r;
}
```

### Iterative insert (asked in the Makeup paper)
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

## 5.4 Deletion (three cases)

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

---

## 5.5 Common operations of a BST (one-line list)
1. **Search** a key.
2. **Insert** a key.
3. **Delete** a key.
4. **Find minimum** (leftmost) and **maximum** (rightmost).
5. **Traversals** (inorder gives sorted order).
6. **Height** of the tree and **count** of nodes.

---

## 5.6 Constructing a BST (worked examples, verified)

**Method:** insert the keys one by one **in the given order**. First key is the root.


## 5.6.1 Example 1: 100, 85, 45, 55, 120, 20, 70, 90, 115, 65, 130, 145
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


## 5.6.2 Example 2: 100, 85, 45, 55, 110, 20, 70, 65 (June/July 2024, Q.7(a))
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


## 5.6.3 Example 3: 14, 15, 4, 9, 7, 18, 3, 5, 16, 20 (June/July 2024 Supplementary, Q.7(a))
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


## 5.6.4 Example 4: 6, 9, 5, 2, 8, 15, 24, 14, 7, 8, 5, 2 (June/July 2025, Q.8(b))
The **repeated keys 8, 5, 2 are ignored** because a BST holds distinct keys.
```
              6
            /   \
           5     9
          /     /  \
         2     8    15
              /    /  \
             7   14    24
```
| Traversal | Result |
|---|---|
| Inorder | 2 5 6 7 8 9 14 15 24 |
| Preorder | 6 5 2 9 8 7 15 14 24 |
| Postorder | 2 5 7 8 14 24 15 9 6 |

*In short:* **Insert in the given order, ignore duplicates, and check that inorder comes out sorted.**


---

## 5.7 Counting binary trees (named in the syllabus)

### Definition
The number of **different binary trees possible with n nodes** (different shapes).

### Formula
**Number of binary trees with n nodes = (1 / (n + 1)) x C(2n, n)**  (the **Catalan number**).

| n nodes | 0 | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|---|
| Different binary trees | 1 | 1 | 2 | 5 | 14 | 42 |

### Example (n = 3, so 5 trees)
```
 1)  A        2)  A         3)   A         4)   A        5)    A
      \            \             / \           /            /
       B            B           B   C         B            B
        \          /                           \          /
         C        C                             C        C
```
### Points
1. The same formula counts the number of **distinct BSTs** that can be made from n different keys.
2. It also equals the number of ways to **parenthesize** n + 1 factors, and the number of **stack permutations** of n elements.
3. For n = 3: (1/4) x C(6,3) = (1/4) x 20 = **5**.

*In short:* **Number of binary trees with n nodes = Catalan number = C(2n,n) / (n+1).**
