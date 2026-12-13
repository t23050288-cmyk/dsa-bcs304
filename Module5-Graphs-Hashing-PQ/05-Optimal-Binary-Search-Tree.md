# 5. Optimal Binary Search Tree (OBST)

Covers: "Write a short note on optimal binary search trees", "Construct an optimal binary search tree for the given keys and probabilities", "Construct the OBST for (do, if, int, while)".

---

## 5.1 Definition

An **optimal binary search tree** is a BST built from a **fixed set of sorted keys with known search probabilities** so that the **expected (average) cost of a search is the smallest possible**.

### Why we need it
1. In an ordinary BST, the shape depends only on the **insertion order**, so a frequently searched key may sit deep in the tree.
2. In an OBST, **frequently searched keys are placed near the root** and rarely searched keys go lower.
3. Used in **compilers** (searching reserved words such as do, if, int, while) and in **dictionaries**.

### Terms used
| Symbol | Meaning |
|---|---|
| a1 < a2 < ... < an | the keys in sorted order |
| p(i) | probability (or frequency) of a **successful search** for key ai |
| q(i) | probability of an **unsuccessful search** that falls in the gap between a(i) and a(i+1). q(0) is before a1, q(n) is after an |
| **Internal node** | holds a key |
| **External (failure) node** | a square leaf standing for a failed search, one per gap, so there are n + 1 of them |

### Cost of a tree (root is at level 1)
**cost = sum of p(i) x level(ai)  +  sum of q(j) x ( level(external j) - 1 )**

---

## 5.2 Recurrence used to build the table

For every range of keys from i to j:

| Quantity | Formula |
|---|---|
| **W(i, j)** weight | W(i, j) = W(i, j-1) + p(j) + q(j), with W(i, i) = q(i) |
| **C(i, j)** cost | C(i, j) = W(i, j) + **min over k in (i+1 .. j)** of [ C(i, k-1) + C(k, j) ], with C(i, i) = 0 |
| **R(i, j)** root | the value of **k** that gives that minimum |

### Steps
1. Fill W, C and R for ranges of **size 0**, then size 1, 2, 3 and so on up to n.
2. The **answer** is **C(0, n)** and the **root of the whole tree** is **R(0, n)**.
3. To draw the tree: root = key R(0, n). Its left subtree is the tree for the range (0, R-1), its right subtree is for (R, n). Repeat.
4. Time **O(n^3)**, or **O(n^2)** with the Knuth improvement (look only between R(i, j-1) and R(i+1, j)).

*In short:* **Build tables W, C, R from small ranges to large, pick the k that gives the minimum cost, and draw the tree from R.**

---

## 5.3 Worked example 1: June/July 2025 Makeup Q.9(b) (verified)

**Given:** n = 4. Keys (a1, a2, a3, a4) = (do, if, int, while). p = (3, 3, 1, 1). q = (2, 3, 1, 1, 1).

### Step 1: ranges of size 0
W(i, i) = q(i) and C(i, i) = 0.
| | [0,0] | [1,1] | [2,2] | [3,3] | [4,4] |
|---|---|---|---|---|---|
| W | 2 | 3 | 1 | 1 | 1 |
| C | 0 | 0 | 0 | 0 | 0 |

### Step 2: ranges of size 1
W(i, i+1) = W(i, i) + p(i+1) + q(i+1)
| Range | W | C | R |
|---|---|---|---|
| [0,1] | 2 + 3 + 3 = **8** | 8 | 1 |
| [1,2] | 3 + 3 + 1 = **7** | 7 | 2 |
| [2,3] | 1 + 1 + 1 = **3** | 3 | 3 |
| [3,4] | 1 + 1 + 1 = **3** | 3 | 4 |

### Step 3: ranges of size 2
| Range | W | C = W + min(...) | R |
|---|---|---|---|
| [0,2] | 12 | 12 + 7 = **19** (k = 1: C(0,0) + C(1,2) = 7; k = 2: C(0,1) + C(2,2) = 8) | 1 |
| [1,3] | 9 | 9 + 3 = **12** (k = 2: 0 + C(2,3) = 3; k = 3: 7 + 0 = 7) | 2 |
| [2,4] | 5 | 5 + 3 = **8** (k = 3: 0 + C(3,4) = 3; k = 4: 3 + 0 = 3) | 3 |

### Step 4: ranges of size 3
| Range | W | C | R |
|---|---|---|---|
| [0,3] | 14 | **25** | 2 |
| [1,4] | 11 | **19** | 2 |

### Step 5: the whole range
| Range | W | C | R |
|---|---|---|---|
| **[0,4]** | **16** | **32** | **2** |

**Result:** The root is **R(0,4) = 2, the key "if"**. The minimum cost is **32**.

### Building the tree
- Root = key 2 = **if**. Left keys: (0, 1) which is **do**. Right keys: (2, 4) which is **int, while**.
- For **[2,4]**, R = 3, so the root is **int**, with **while** as its right child.
```
                 if
               /    \
             do      int
                        \
                        while
```
### Check of the cost from the definition
| Key | p | level | p x level |
|---|---|---|---|
| if | 3 | 1 | 3 |
| do | 3 | 2 | 6 |
| int | 1 | 2 | 2 |
| while | 1 | 3 | 3 |
| | | | **14** |

External nodes (failures) have levels 3, 3, 3, 4, 4, so their cost = 2x2 + 3x2 + 1x2 + 1x3 + 1x3 = **18**.
Total = 14 + 18 = **32**, which matches C(0,4).

---

## 5.4 Worked example 2: June/July 2024 Supplementary Q.10(b) and Dec 2024 Q.10(b)

**Given:** keys A, B, C, D, E with probabilities 0.25, 0.20, 0.05, 0.20, 0.30. Only **successful searches** are given, so take **q = 0**.

### Tables (verified)
| Range | W | C | R |
|---|---|---|---|
| [0,1] A | 0.25 | 0.25 | 1 |
| [1,2] B | 0.20 | 0.20 | 2 |
| [2,3] C | 0.05 | 0.05 | 3 |
| [3,4] D | 0.20 | 0.20 | 4 |
| [4,5] E | 0.30 | 0.30 | 5 |
| [0,2] A,B | 0.45 | 0.65 | 1 |
| [1,3] B,C | 0.25 | 0.30 | 2 |
| [2,4] C,D | 0.25 | 0.30 | 4 |
| [3,5] D,E | 0.50 | 0.70 | 5 |
| [0,3] A,B,C | 0.50 | 0.80 | 1 |
| [1,4] B,C,D | 0.45 | 0.75 | 2 |
| [2,5] C,D,E | 0.55 | 0.85 | 5 |
| [0,4] A to D | 0.70 | 1.25 | 2 |
| [1,5] B to E | 0.75 | 1.35 | 4 |
| **[0,5] A to E** | **1.00** | **2.10** | **2** |

**Result:** root = **B**, minimum expected cost = **2.10**.

### Tree
- Root **B**. Left: A. Right: keys C, D, E (range [2,5], R = 5, so root **E**).
- E's left subtree: keys C, D (range [2,4], R = 4, so root **D**, with **C** as its left child).
```
            B
          /   \
         A     E
              /
             D
            /
           C
```
### Check
Levels: B = 1, A = 2, E = 2, D = 3, C = 4.
Cost = 0.20x1 + 0.25x2 + 0.30x2 + 0.20x3 + 0.05x4 = 0.20 + 0.50 + 0.60 + 0.60 + 0.20 = **2.10**. Correct.

---

## 5.5 Points to remember
1. OBST needs the keys **sorted** and their **probabilities** known in advance.
2. The root is **not always** the key with the highest probability. It is the key that balances the left and right weights best.
3. The tree built is **not necessarily balanced** (an AVL tree is balanced, an OBST is cost-optimal).
4. W(i, j) is the **total probability** of everything in the range, so it is added **once per level the range sits below the root**.
5. Number of external nodes = **n + 1**.

*In short:* **OBST = BST of minimum expected search cost. Fill W, C, R tables, root = R(0, n), cost = C(0, n).**
