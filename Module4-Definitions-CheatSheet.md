# Module 4: All Definitions Cheat Sheet (Trees and Binary Search Trees)

> Read this once before the exam. Each term: **simple definition, key points, memory line.**

---

## 1. Tree
**What it is:** A non-linear hierarchical data structure with one **root** and subtrees below it. No cycles, `n` nodes have `n - 1` edges.
**Memory line:** *Root on top, leaf at the bottom, level starts at 1.*

## 2. Tree terms (the six to write)
Root (top node), Parent, Child, Sibling (same parent), Leaf (no children), Degree (number of children), Level (root = 1), Height (number of levels).

## 3. Binary tree
**What it is:** Every node has **at most two children**, left and right.
**Facts:** max nodes at level i = 2^(i-1). Max nodes in height k = 2^k - 1. Leaves = nodes with two children + 1.

## 4. Full, complete, skewed
- **Full:** every level completely filled, 2^k - 1 nodes.
- **Complete:** all levels full except the last, which is filled left to right.
- **Skewed:** every node has only a left child, or only a right child.

## 5. Array representation
Root at 1. **Left = 2i, Right = 2i + 1, Parent = i / 2.** Good for complete trees, wastes memory for skewed.

## 6. Linked representation
Node = `left | data | right`. Dynamic, easy insert and delete, parent is hard to find.

## 7. Traversals
| Name | Order |
|---|---|
| Inorder | Left, Data, Right |
| Preorder | Data, Left, Right |
| Postorder | Left, Right, Data |
| Level order | Row by row (queue) |
Expression tree: **inorder = infix, preorder = prefix, postorder = postfix.**

## 8. Build a tree from two traversals
**Postorder last (or preorder first) = root.** Find it in inorder: left part = left subtree, right part = right subtree. Repeat.

## 9. Threaded binary tree
**What it is:** NULL pointers are replaced by **threads** to the inorder predecessor (left) or successor (right). Needs two flag bits per node. Gives inorder traversal **without recursion or stack**.

## 10. Binary search tree (BST)
**What it is:** Left subtree keys smaller, right subtree keys larger. **Inorder gives sorted order.** Search, insert, delete are O(h).
**Delete cases:** leaf (remove), one child (replace by child), two children (replace by inorder successor, then delete it).

## 11. Counting binary trees
Number of binary trees with n nodes = **C(2n, n) / (n + 1)** (Catalan). For n = 3 it is 5.

## 12. Forest
A **set of disjoint trees**. Convert to a binary tree with **left = first child, right = next sibling**, and join the roots as siblings.

## 13. Selection tree
A complete binary tree where each internal node holds the **winner** of its two children. Used to **merge k sorted runs**. Replay only the path of the replaced leaf, O(log k). Two kinds: winner tree and loser tree.

## 14. Disjoint sets
Sets with no common element. Operations: **Union** and **Find**. **Weighted union:** smaller tree under the larger. **Collapsing find:** make every node on the path point to the root, so later finds are faster.

---

### One-line revision
Tree = hierarchy. Binary = max 2 children. BST = left < node < right. Inorder of BST = sorted. Thread = NULL pointer reused. Forest to binary tree = first child left, sibling right. Selection tree merges runs. Collapsing find is faster than simple find.

## Extra terms
- **Extended binary tree (2-tree):** NULL links replaced by square external nodes, so every internal node has two children. External nodes = internal nodes + 1.
- **NULL links:** a binary tree with n nodes has **n + 1** NULL links, reused as **threads** in a threaded tree.
- **Left child, right sibling:** a general tree stored with only two pointers per node. Rotate it 45 degrees to get a binary tree.
- **Iterative inorder:** push left nodes on a stack, pop and print, go right.
- **Satisfiability:** is there a true/false assignment that makes a formula true. Try all 2^n, evaluate in postorder.
