# 8. Extra Tree Topics (extended binary trees, general tree storage, iterative inorder, threaded insertion)

These are in the textbook chapter and can be asked as short notes. All programs here are in `programs/TreeExtras.c` (compiled and run).

---

## 8.1 Extended binary tree (2-tree)

### Definition
An **extended binary tree** is a binary tree in which **every empty (NULL) subtree is replaced by a special node**, so that **every internal node has exactly two children**.

### Points
1. The **original nodes** are called **internal nodes** (drawn as circles).
2. The **special nodes** that replace the NULL links are called **external nodes** (drawn as squares).
3. Every external node is a leaf. Every internal node has exactly **two** children.
4. A binary tree with `n` internal nodes has exactly **n + 1 external nodes**. (Same fact as: a binary tree with n nodes has n + 1 NULL links.)
5. It is also called a **2-tree**.
6. Used to study the cost of searching (path lengths) and in Huffman coding.

### Diagram
```
 Original tree          Extended tree
      A                      A
     / \                    / \
    B   C                  B   C
                          / \ / \
                         []  [] [] []
```
Here n = 3 internal nodes, 4 external nodes, and 4 = 3 + 1.

*In short:* **Fill every NULL with a square node, and external nodes = internal nodes + 1.**

---

## 8.2 NULL links and why threads are used

1. A binary tree with `n` nodes has `2n` link fields in total.
2. Only `n - 1` of them are used (one for each edge), so **n + 1 links are NULL**.
3. Those wasted NULL links are reused as **threads** in a threaded binary tree.

Check with code: tree with 5 nodes has 6 NULL links (n + 1 = 6). Verified in `TreeExtras.c`.

---

## 8.3 Storing a general tree (not binary)

A general tree node can have any number of children, so three ways are used.

### (a) List representation
Write the tree as a nested list: **root first, then the list of its subtrees**.
```
        A
      / | \
     B  C  D
    / \    |
   E   F   G

List form:  ( A ( B ( E, F ), C, D ( G ) ) )
```
Each node holds the data and pointers to all its children. A node with `k` children needs `k` pointer fields, so nodes have **different sizes**.

### (b) Left child, right sibling representation
Every node has **only two pointers** whatever its degree.

| Field | Meaning |
|---|---|
| left child | points to the **first (leftmost) child** |
| right sibling | points to the **next sibling to the right** |

```
 node:  [ data | left child | right sibling ]
```
Rule: leftmost child goes down-left, next sibling goes right.

### (c) Degree-two tree (binary tree) representation
Take the left child, right sibling drawing and **rotate it by 45 degrees clockwise**, so right-sibling pointers become right-child pointers. The result is an ordinary binary tree.

### Points
1. (a) wastes memory when node degrees differ.
2. (b) and (c) use **fixed-size nodes**, so they are preferred.
3. (c) is the method used to **convert a forest into a binary tree** (section 6.2).

*In short:* **List = nested brackets. Left child right sibling = two pointers. Rotate it and you get a binary tree.**

---

## 8.4 Iterative inorder traversal (no recursion)

### Idea
Use an explicit **stack** instead of the system stack.
1. Keep going **left**, pushing every node on the stack.
2. When you cannot go left, **pop** a node and **print** it.
3. Move to its **right child** and repeat.
4. Stop when the stack is empty and the current node is NULL.

```c
void iterInorder(struct node *node) {
    struct node *stack[50]; int top = -1;
    for (;;) {
        for (; node; node = node->left) stack[++top] = node;   /* push left nodes */
        if (top == -1) break;                                   /* stack empty: stop */
        node = stack[top--];                                    /* pop */
        printf("%d ", node->data);                              /* visit */
        node = node->right;
    }
}
```
Output for the tree 1(2(4,5),3): **4 2 5 1 3**.

Time **O(n)**, extra space **O(h)** for the stack.

---

## 8.5 Level order traversal using a queue (recap)
1. Put the root in a queue.
2. Remove the front node, **print** it, and add its left child then right child.
3. Repeat until the queue is empty.

Output for the same tree: **1 2 3 4 5**.

---

## 8.6 Inserting a node into a threaded binary tree

### Problem
Insert node `r` as the **right child** of node `s`.

### Two cases
| Case | What to do |
|---|---|
| **s has no right subtree** (its right link is a thread) | Simple. r takes over s's right thread, r's left thread points to s, and s now points to r as a real child. |
| **s has a right subtree** | After the same steps, r becomes the **inorder predecessor** of the leftmost node of that subtree, so that node's **left thread must be changed to point to r**. |

### Function
```c
void insertRight(struct tnode *s, struct tnode *r) {
    struct tnode *temp;
    r->right = s->right;  r->rthread = s->rthread;   /* r gets s's old right link */
    r->left  = s;         r->lthread = 1;            /* r's left thread points to s */
    s->right = r;         s->rthread = 0;            /* r is now a real child of s */
    if (!r->rthread) {                               /* r has a right subtree */
        temp = insucc(r);                            /* leftmost node of that subtree */
        temp->left = r;                              /* fix its left thread */
    }
}
```
Tested: tree B A C, `insertRight(C, D)` gives B A C D, then `insertRight(A, E)` gives **B A E C D**, so E correctly sits between A and C.

*In short:* **Copy s's right link to r, point r's left thread to s, make r the right child of s, then fix the one left thread that used to point to s.**

---

## 8.7 The satisfiability problem (tree application)

### Idea
A **logical formula** (variables x1, x2, ..., xn joined by AND, OR, NOT) is stored as a **binary tree**. The question: **is there an assignment of true/false to the variables that makes the whole formula true?**

### Points
1. Operators are stored in internal nodes, variables in leaves.
2. With `n` variables there are **2^n** possible assignments.
3. **Brute-force method:** try every assignment, **evaluate the tree in postorder**, stop when the root becomes true.
4. Time = **O(g x 2^n)**, where g is the time to substitute values and evaluate once.
5. Precedence: NOT is highest, then AND, then OR.

### Example
Formula `(x1 AND NOT x2) OR (NOT x1 AND x3) OR NOT x3`. With three variables there are 8 combinations, from (T,T,T) to (F,F,F). The first combination that gives true at the root is printed. If none, print "No satisfiable combination".

### Node (four fields)
```c
struct node { struct node *left; int data; int value; struct node *right; };
/* data: not, and, or, true, false      value: result after evaluation */
```
*In short:* **Formula as a tree, try all 2^n assignments, evaluate postorder, first true wins.**
