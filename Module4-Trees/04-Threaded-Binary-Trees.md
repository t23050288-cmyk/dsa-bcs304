# 4. Threaded Binary Trees

Covers: "Define threaded binary tree, discuss in-threaded binary tree", "Construct threaded binary tree for A to I", "Design threaded binary tree for 10, 20, 30, 40, 50", "Advantages of threaded binary tree over binary tree".

---

## 4.1 Why we need it

In a linked binary tree with `n` nodes there are **2n** pointer fields, but only **n - 1** of them are used. So **n + 1 pointers are NULL**, which is wasted space. Threaded trees use these NULL pointers to store useful links.

## 4.2 Definition

A **threaded binary tree** is a binary tree in which the **NULL pointers are replaced by pointers (called threads) to other nodes**, so that the tree can be traversed **without recursion or a stack**.

### Points
1. Rule for **in-threaded** binary tree (threads follow **inorder**):
   - If a node's **left child is NULL**, its left pointer points to its **inorder predecessor**.
   - If a node's **right child is NULL**, its right pointer points to its **inorder successor**.
2. We need to tell a **real child pointer** from a **thread**, so each node gets **two extra flag bits**: `leftThread` and `rightThread` (1 = thread, 0 = real child).
3. A **head node** is added. The leftmost node's left thread and the rightmost node's right thread point to the head node.
4. In-threaded = threads based on inorder. (Pre-threaded and post-threaded also exist but inorder is the one asked in exams.)

### Node structure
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

---

## 4.3 Advantages over an ordinary binary tree

1. **Inorder traversal without recursion** and **without a stack**, so it is faster and uses no extra memory.
2. The **wasted NULL pointers are used**, so memory is better used.
3. **Predecessor and successor** of a node are found directly in O(1).
4. Traversal is simple: follow threads.
5. Faster searching along inorder.

**Disadvantage:** insertion and deletion are more complex because threads must be updated, and each node needs two extra flag bits.

*In short:* **Thread = NULL pointer reused to point to the inorder predecessor or successor. Gives stackless inorder traversal.**

---

## 4.4 Inorder traversal of an in-threaded tree (no stack)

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

## 4.5 Worked example 1: threaded tree for A, B, C, D, E, F, G, H, I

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

### Threads (computed from the inorder order above)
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

### Diagram (dotted arrows are threads)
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

## 4.6 Worked example 2: threaded tree for 10, 20, 30, 40, 50 (June/July 2025)

Inserted as a **binary search tree** (each is bigger than the previous), so it is a right-skewed tree:
```
   10
     \
      20
        \
         30
           \
            40
              \
               50
```
Inorder: **10 20 30 40 50**.

| Node | Left pointer | Right pointer |
|---|---|---|
| 10 | thread to **head** | child 20 |
| 20 | thread to **10** | child 30 |
| 30 | thread to **20** | child 40 |
| 40 | thread to **30** | child 50 |
| 50 | thread to **40** | thread to **head** |

*In short:* **Write the inorder sequence first. Every empty left link points to the node before it, every empty right link points to the node after it. The ends point to the head.**
