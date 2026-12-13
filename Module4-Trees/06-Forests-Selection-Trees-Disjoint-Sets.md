# 6. Forests, Selection Trees and Disjoint Sets

Covers: "Define forest, transform a forest into a binary tree and traverse", "Transforming a forest into a binary tree", "Selection trees with an example", "Types of selection trees, construct first winners", "Disjoint sets: weighted union, simple find and collapsing find".

---

## 6.1 Forest

### Definition
A **forest** is a **set of zero or more disjoint trees**. If we remove the root of a tree, the subtrees that are left form a forest.

```
   Forest of 2 trees:

        A               X
       / \             / \
      B   C           Y   Z
```

---

## 6.2 Transforming a forest into a binary tree

### Rule (left child, right sibling)
1. Make the **first (leftmost) child** of a node its **left child**.
2. Make the **next sibling** of a node its **right child**.
3. The **roots of the different trees** of the forest are also treated as **siblings**, so link them with right pointers.
4. The root of the first tree becomes the root of the binary tree.

### Algorithm in words
1. Take the first tree, convert it with the rule above.
2. Take the second tree, convert it, and attach its root as the **right child of the first root**.
3. Repeat for every tree.

---

## 6.3 Worked example 1: Model paper Q.08(b)

Forest (two trees):
```
        B                    C
      / | \                 / \
     D  E  F               G   H
       / \                 |
      I   J                K
```
### Step by step
- Tree 1: B's first child is D (left). D's next sibling is E (D right), E's next sibling is F (E right). E's first child is I (E left), I's next sibling is J (I right).
- Tree 2: C's first child is G (left). G's next sibling is H (G right). G's first child is K (G left).
- Join: root C becomes the **right child of B**.

### Resulting binary tree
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

### Traversals of the resulting binary tree (verified)
| Traversal | Result |
|---|---|
| **Inorder** | D I J E F B K G H C |
| **Preorder** | B D E I J F C G K H |
| **Postorder** | J I F E D K H G C B |

---

## 6.4 Worked example 2: Makeup paper Q.7(b)

Tree (a forest of one tree): A has children B, C, D. C has children e, f, g. g has children h, i.
```
          A
        / | \
       B  C  D
        / | \
       e  f  g
            / \
           h   i
```
### Binary tree
| Node | Left (first child) | Right (next sibling) |
|---|---|---|
| A | B | none |
| B | none | C |
| C | e | D |
| e | none | f |
| f | none | g |
| g | h | none |
| h | none | i |
| i | none | none |
| D | none | none |

```
            A
           /
          B
           \
            C
           / \
          e    D
           \
            f
             \
              g
             /
            h
             \
              i
```
| Traversal | Result |
|---|---|
| Inorder | B e f h i g C D A |
| Preorder | A B C e f g h i D |
| Postorder | i h g f e D C B A |

*In short:* **First child goes left, next sibling goes right, and the roots of the trees are siblings of each other.**

---

## 6.5 Selection trees

### Definition
A **selection tree** (tournament tree) is a **complete binary tree** in which each **internal node stores the winner** of the two nodes below it. It is used to **merge many sorted sequences (runs)** or to pick the smallest (or largest) of k items quickly.

### Points
1. The **leaves** are the current front elements of the k **runs** (sorted sequences).
2. **Winner tree:** each internal node holds the **winner** (smaller key for a min tree) of its two children, so the **root holds the overall winner**.
3. **Loser tree:** each internal node holds the **loser** of the match, and the overall winner is stored above the root. It makes **re-playing after a replacement faster** because only one comparison per level against the stored loser is needed.
4. After the winner is removed, the next element of **that run** takes its place and **only the path from that leaf to the root** is replayed, which takes **O(log k)** time.
5. To merge k runs with n elements in total, the time is **O(n log k)**.
6. Used for **external sorting** (merging sorted runs from disk) and for finding the next smallest item.

### Two types
| Winner tree | Loser tree |
|---|---|
| Internal node stores the winner | Internal node stores the loser |
| Overall winner is at the root | Overall winner is kept separately above the root |
| Replay needs the sibling's value | Replay compares with the stored loser, so fewer accesses |

### Example: min winner tree with 4 runs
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

## 6.6 Worked numerical: first winners (verified)

### Makeup 2025, Q.8(a): first 4 winners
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

### Model paper Q.07(c): first 5 winners (min winner tree)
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

## 6.7 Disjoint sets and the union-find idea

### Definition
**Disjoint sets** are sets with **no element in common**. The two main operations are:
1. **Union(i, j)**: merge the two sets that contain i and j.
2. **Find(i)**: find which set element i belongs to (returns the **root** of its tree).

### Representation (linked list of trees)
Each set is a **tree**. Each element stores only its **parent** in an array. A **root** points to itself (or stores a negative size).

### Weighted union rule
When merging two trees, make the **smaller tree a child of the larger tree** (compare the number of nodes). This keeps the trees short, the height is at most **log2 n + 1**.

### Simple find
Follow parent links up to the root. Time = depth of the element.

### Collapsing find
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

## 6.8 Worked numerical: Model paper Q.08(c) (verified)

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

### Final tree (root 0)
```
               0
           /   |   \
          1    2    4
               |   / \
               3  5    6
                       |
                       7
```
### Finds on all 8 elements (number of links followed)
| Element | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | Total |
|---|---|---|---|---|---|---|---|---|---|
| Simple find (links) | 0 | 1 | 1 | 2 | 1 | 2 | 2 | 3 | **12** |

- **Simple find:** 12 links for the 8 finds, and it stays 12 every time the 8 finds are repeated.
- **Collapsing find:** the first round of 8 finds follows **11** links, and then every element points directly to root 0 (parent array 0 0 0 0 0 0 0 0). A second round of 8 finds follows only **7** links (one each for the 7 non-root elements).

**Conclusion:** both find the same roots, but **collapsing find is more efficient** because it flattens the tree, so repeated finds are faster.

*In short:* **Union by weight keeps trees short, collapsing find flattens them, so collapsing find is the more efficient.**
