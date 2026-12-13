# 3. Binary Tree Traversals

Covers: "inorder, preorder, postorder and level order with recursive function", "find traversals for the given tree", "construct tree from inorder and postorder", "traversals of an expression tree", "copying and testing of binary tree".

---

## 3.1 Traversal

### Definition
Traversal means **visiting every node of the tree exactly once** in a particular order. A binary tree has three parts: **L** (left subtree), **D** (data or root) and **R** (right subtree).

### The four traversals
| Traversal | Order | Memory trick |
|---|---|---|
| **Inorder** | Left, Data, Right | Data **in** the middle |
| **Preorder** | Data, Left, Right | Data **pre** (before) children |
| **Postorder** | Left, Right, Data | Data **post** (after) children |
| **Level order** | Level by level, left to right (uses a queue) | Top to bottom |

*In short:* **In = LDR, Pre = DLR, Post = LRD, Level = row by row.**

---

## 3.2 Recursive C functions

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

### Level order (needs a queue)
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

### Points
1. The base condition `if (r)` stops the recursion at a NULL pointer.
2. Only the **position of `printf`** changes between inorder, preorder and postorder.
3. Time is **O(n)** because each node is visited once.
4. Level order uses a **queue**, the other three use the **recursion stack**.

Verified by running `programs/TreeTraversals.c`.

---

## 3.3 Worked example (this is how to write it in the exam)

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

### How to get it, step by step (inorder)
1. Go to the leftmost node: D. Visit D.
2. Back to B. Visit B.
3. Go right of B: E. First E's left subtree: H. Visit H, then E, then I.
4. Back to A. Visit A.
5. Go right of A: C. Left of C is F. Visit F, then C, then G.

Result: D B H E I A F C G.

---

## 3.4 Traversals of the tree in the Dec 2023 / Makeup papers


## 3.4.1 Makeup 2025, Q.5(b): the tree is a chain A, B, C with C having D and E, E having F, and F having G on the right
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


## 3.4.2 June/July 2025, Q.6(b): tree with root 9
```
         9
       /   \
      8     7
     / \   /
    6   5 4
```
| Traversal | Result |
|---|---|
| Inorder | 6 8 5 9 4 7 |
| Preorder | 9 8 6 5 7 4 |
| Postorder | 6 5 8 4 7 9 |


---

## 3.5 Traversal of an expression tree

Expression: **3 + 4 * (7 - 6) / 4 + 3** (June/July 2024 Supplementary, Q.6c)

### Step 1: respect precedence
`*` and `/` come before `+`. Brackets come first. Evaluate left to right for equal precedence:
`3 + ((4 * (7 - 6)) / 4) + 3`

### Step 2: the tree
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

### Step 3: traversals
| Traversal | Result | Meaning |
|---|---|---|
| **Inorder** | 3 + 4 * ( 7 - 6 ) / 4 + 3 | Infix (put the brackets back) |
| **Preorder** | + + 3 / * 4 - 7 6 4 3 | **Prefix** expression |
| **Postorder** | 3 4 7 6 - * 4 / + 3 + | **Postfix** expression |

Value check: 7 - 6 = 1, 4 * 1 = 4, 4 / 4 = 1, 3 + 1 = 4, 4 + 3 = **7**.

*In short:* **Inorder of expression tree = infix, preorder = prefix, postorder = postfix.**

---

## 3.6 Construct a binary tree from two traversals

### Rule
1. **Postorder: the LAST element is the root.** (For preorder, the first element is the root.)
2. Find that root in the **inorder** list. Everything to its **left** is the left subtree, everything to its **right** is the right subtree.
3. Repeat for each part.

### Model paper Q.07(b)
- Inorder: **G D H B A E I C F**
- Postorder: **G H D B I E F C A**

| Step | Root | Left part (inorder) | Right part (inorder) |
|---|---|---|---|
| 1 | **A** (last of postorder) | G D H B | E I C F |
| 2 | Left: postorder G H D B, root **B** | G D H | (empty) |
| 3 | Root **D** (last of G H D) | G | H |
| 4 | Right of A: postorder I E F C, root **C** | E I | F |
| 5 | Root **E** (last of I E) | (empty) | I |

### Resulting tree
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

## 3.7 Copying and testing equality of binary trees

### Copy a binary tree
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

### Test whether two binary trees are equal
```c
int equal(struct node *a, struct node *b) {
    return ( !a && !b ) ||
           ( a && b && a->data == b->data &&
             equal(a->left, b->left) && equal(a->right, b->right) );
}
```

### Points
1. `copy` uses **postorder**: copy the left, copy the right, then fill the data.
2. `equal` returns 1 only if both trees are empty, or both roots match and both subtrees are equal.
3. Both visit each node once, so time is **O(n)**.
