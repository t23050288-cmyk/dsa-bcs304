# 3. Hashing: Hash Functions, Collision, Static and Dynamic Hashing

Covers: "Define hashing, explain hash functions with examples", "What is collision, methods to resolve it, explain linear probing", "Insert keys using linear probing", "Chained hashing with pros and cons", "Static hashing and dynamic hashing", "Dynamic hashing using directories and directory-less", "Properties of a good hash function".

---

## 3.1 Hashing

### Definition
**Hashing** is a technique to store and find data **directly**, using a **hash function** that converts a **key** into an **address (index)** in a table called the **hash table**.

### Points
1. Search, insert and delete take **O(1)** time on average, much faster than searching a list.
2. **Hash function h(k)** maps a key k to a table index from 0 to m - 1.
3. The table is divided into **buckets**. Each bucket has one or more **slots**.
4. **Identifier density** = n / T (keys stored / total possible keys). **Loading density (load factor)** = n / (s x b), where s = slots per bucket and b = number of buckets.
5. If two keys give the **same address**, a **collision** happens. If a bucket has no room left, an **overflow** happens.

### Diagram
```
 key 72 ---> h(72) = 72 mod 10 = 2 ---> [2] 72
 key 27 ---> h(27) = 27 mod 10 = 7 ---> [7] 27
 hash table:  [0] [1] [2]=72 [3] [4] [5] [6] [7]=27 [8] [9]
```
*In short:* **Hashing = key goes through a function and lands straight at its address.**

---

## 3.2 Properties of a good hash function
1. **Easy and fast** to compute.
2. **Uniform distribution:** spreads the keys evenly over the table.
3. **Few collisions.**
4. Uses **all parts of the key**.
5. **Deterministic:** the same key always gives the same address.
6. The address always lies **within the table range** (0 to m - 1).

---

## 3.3 Different types of hash functions (verified examples)

| No. | Method | Idea | Example |
|---|---|---|---|
| 1 | **Division (modulo)** | h(k) = k mod m. Choose m as a **prime number** for better spread | 1234 mod 10 = **4**, and 1234 mod 11 = **2** |
| 2 | **Mid-square** | Square the key, take the **middle digits** as the address | 123 x 123 = 15129, middle two digits = **51** |
| 3 | **Folding (shift)** | Cut the key into equal parts and **add** the parts | 123456789 gives 123 + 456 + 789 = 1368, last 3 digits = **368** |
| 4 | **Folding (boundary)** | Same, but **reverse every alternate part** before adding | 123 + 654 + 789 = **1566** |
| 5 | **Digit extraction** | Pick certain digits of the key | key 7392416, digits at positions 2, 4, 6 give **321** |
| 6 | **Multiplication** | h(k) = floor( m x frac(k x A) ), with A about 0.618 | k = 123, m = 100: 123 x 0.618 = 76.014, fractional part 0.014, so floor(1.4) = **1** |
| 7 | **String key** | Add the ASCII codes of the characters, then take mod m | "ABC" = 65 + 66 + 67 = 198, 198 mod 11 = **0** |

*In short:* **Division, mid-square, folding, digit extraction, multiplication.** Write the three you remember best with one number example each.

---

## 3.4 Collision and collision resolution

### Definition
A **collision** occurs when **two different keys hash to the same address**.

### Methods to resolve collision
There are two families.

**A. Open addressing (closed hashing):** find another empty slot **inside the table**.
| Method | Next position tried |
|---|---|
| **Linear probing** | (h(k) + i) mod m for i = 0, 1, 2, ... (try the next slot, then the next) |
| **Quadratic probing** | (h(k) + i x i) mod m |
| **Double hashing** | (h1(k) + i x h2(k)) mod m, using a second hash function |

**B. Chaining (open hashing, separate chaining):** each table slot holds a **linked list** of all keys that hash there. No key is ever moved elsewhere in the table.

### Linear probing: algorithm
```
insert(key):
    i = key mod m
    while table[i] is not empty:
        i = (i + 1) mod m          /* try the next slot, wrap around */
    table[i] = key
```
### C function (verified program `programs/HashTable.c`)
```c
#define M 10
int table[M];                       /* -1 means empty */

void insertLP(int key) {
    int i = key % M, count = 0;
    while (table[i] != -1 && count < M) { i = (i + 1) % M; count++; }
    if (count == M) { printf("table full\n"); return; }
    table[i] = key;
}
```

### Problem with linear probing
**Primary clustering:** keys pile up into long runs of filled slots, so later keys need more probes.

*In short:* **Collision = same address. Fix it by moving to another slot (probing) or by hanging a list at the slot (chaining).**

---

## 3.5 Worked linear probing examples (verified by program)


## 3.5.1 Example 1: June/July 2024 Supplementary Q.10(a), keys 72, 27, 36, 24, 63, 81, 92, 101, table size 10
| Key | k mod 10 | Slots tried | Placed in |
|---|---|---|---|
| 72 | 2 | 2 | **2** |
| 27 | 7 | 7 | **7** |
| 36 | 6 | 6 | **6** |
| 24 | 4 | 4 | **4** |
| 63 | 3 | 3 | **3** |
| 81 | 1 | 1 | **1** |
| 92 | 2 | 2 (full), 3 (full), 4 (full), 5 | **5** (collision) |
| 101 | 1 | 1, 2, 3, 4, 5, 6, 7 (all full), 8 | **8** (collision) |

**Final table:**
```
 [0] --   [1] 81   [2] 72   [3] 63   [4] 24
 [5] 92   [6] 36   [7] 27   [8] 101  [9] --
```
Collisions: 2 (keys 92 and 101).


## 3.5.2 Example 2: June/July 2025 Makeup Q.10(a), keys 12, 13, 15, 16, 74, 75, 83, 42
The paper gives no table size, so the working assumption is **size 10** (write this line in the answer).
| Key | k mod 10 | Slots tried | Placed in |
|---|---|---|---|
| 12 | 2 | 2 | **2** |
| 13 | 3 | 3 | **3** |
| 15 | 5 | 5 | **5** |
| 16 | 6 | 6 | **6** |
| 74 | 4 | 4 | **4** |
| 75 | 5 | 5 (full), 6 (full), 7 | **7** (collision) |
| 83 | 3 | 3, 4, 5, 6, 7 (full), 8 | **8** (collision) |
| 42 | 2 | 2, 3, 4, 5, 6, 7, 8 (full), 9 | **9** (collision) |

**Final table:**
```
 [0] --   [1] --   [2] 12   [3] 13   [4] 74
 [5] 15   [6] 16   [7] 75   [8] 83   [9] 42
```


## 3.5.3 Same keys as Example 1 with other methods (for comparison)
| Method | Final table (slots 0 to 9) |
|---|---|
| Linear probing | -- 81 72 63 24 **92** 36 27 **101** -- |
| Quadratic probing | -- 81 72 63 24 **101** 36 27 **92** -- |

*In short:* **Take key mod size. If the slot is taken, move to the next one, wrapping around, until you find an empty slot.**


## 3.6 Chained hashing (separate chaining)

### Definition
In **chained hashing**, every slot of the table is the **head of a linked list**, and all keys with the same hash value are kept in that list.

### Pros and cons
| Advantages | Disadvantages |
|---|---|
| Table **never gets full**, any number of keys fit | Extra **memory for pointers** |
| Deletion is **easy** (remove a node) | Searching a long chain is slow |
| Performance drops **slowly** as the load grows | Poor cache use because nodes are scattered |
| No clustering | Needs dynamic memory allocation |

### Worked example: Model Q.09(a), keys 7, 24, 18, 52, 36, 54, 11, 23, table of 9 locations, h(k) = k mod 9
| Slot | Keys | Slot | Keys |
|---|---|---|---|
| 0 | 18, 36, 54 | 5 | 23 |
| 1 | empty | 6 | 24 |
| 2 | 11 | 7 | 7, 52 |
| 3 | empty | 8 | empty |
| 4 | empty | | |

(18, 36 and 54 all give 0. 7 and 52 both give 7.)
```
 [0] -> 18 -> 36 -> 54 -> NULL
 [1] -> NULL
 [2] -> 11 -> NULL
 [3] -> NULL     [4] -> NULL
 [5] -> 23 -> NULL
 [6] -> 24 -> NULL
 [7] -> 7 -> 52 -> NULL
 [8] -> NULL
```
Load factor = 8 keys / 9 slots = 0.89. Average chain length is under 1 per slot, which gives fast searching.

*In short:* **Chaining = a linked list hanging from each slot. The table never overflows.**

---

## 3.7 Static hashing

### Definition
In **static hashing** the **number of buckets is fixed** when the table is created, and the hash function never changes. Every key always maps to the same bucket.

### Structure
1. The table has **b buckets**, each with **s slots**.
2. h(k) gives a bucket number from 0 to b - 1.
3. **Overflow:** if the home bucket is full, the extra key goes to an **overflow bucket** (overflow chaining) or the next free bucket (open addressing).

### Operations
- **Search:** compute h(k), look in that bucket and in its overflow chain.
- **Insert:** compute h(k), place in the first free slot of that bucket, otherwise in overflow.
- **Delete:** find the key and remove it, then mark the slot free.

### Worked example (verified): 5 buckets, 2 slots each, h(k) = k mod 5, keys 10, 15, 20, 6, 11, 21, 3, 8
| Bucket | Primary slots | Overflow |
|---|---|---|
| 0 | 10, 15 | **20** |
| 1 | 6, 11 | **21** |
| 2 | empty | |
| 3 | 3, 8 | |
| 4 | empty | |
Keys 20 and 21 found their buckets full, so they go to overflow chains.

### Disadvantages
1. If the number of keys grows, **many overflows** happen and searching becomes slow.
2. If you make the table big enough in advance, **space is wasted** when there are few keys.
3. To resize, **all keys must be rehashed** into a new table.

---

## 3.8 Dynamic hashing

### Definition
In **dynamic hashing** the **table grows and shrinks as keys are added or removed**, so there are no long overflow chains and no full rehash.

### Two techniques
**(i) Dynamic hashing using a directory (extendible hashing)**
1. A **directory** of 2^d pointers is kept. d is the **global depth**.
2. The hash value of a key is written in **binary**. The **first d bits** pick a directory entry, which points to a **bucket**.
3. Each bucket has a **local depth** (how many bits it really uses).
4. **Insert:** go to the bucket. If it has room, store the key. If it is **full**:
   - if local depth < global depth, **split** just that bucket and update the directory pointers.
   - if local depth = global depth, **double the directory** (d = d + 1) and then split.
5. Several directory entries can **point to the same bucket**.

**(ii) Directory-less dynamic hashing (linear hashing)**
1. **No directory** is stored. The buckets are placed one after another in memory, so bucket n is found by address.
2. The table grows **one bucket at a time**, always splitting the bucket pointed to by a **split pointer**, in order.
3. Two hash functions are used, h(k) = k mod 2^i and h(k) = k mod 2^(i+1).
4. **Advantage:** saves the directory memory, and the growth is smooth.
5. **Disadvantage:** the bucket that overflows may not be the one that is split, so temporary overflow chains appear.

### Worked trace of extendible hashing (verified), bucket size 2, 4-bit hash values, directory uses the leading bits
| Insert | Hash (4 bits) | What happens | Global depth |
|---|---|---|---|
| 1 | 0001 | goes in bucket for bit 0: [1] | 1 |
| 4 | 0100 | same bucket has room: [1, 4] | 1 |
| 5 | 0101 | bucket [1, 4] is full, local = global, **directory doubles**, bucket splits into [1] (00) and [4, 5] (01) | **2** |
| 7 | 0111 | goes to bucket 01 which holds [4, 5] and is full, local = global, **directory doubles again** and the bucket splits into [4, 5] (010) and [7] (011) | **3** |

Final directory (global depth 3):
```
 000 -> [1]      001 -> [1]       (same bucket, local depth 2)
 010 -> [4, 5]   011 -> [7]
 1xx -> one bucket for all hash values that start with 1
```
Note how **000 and 001 share one bucket**. This is normal.

### Static versus dynamic hashing
| Static hashing | Dynamic hashing |
|---|---|
| Fixed number of buckets | Buckets are added or removed as needed |
| **Overflow chains** grow when the table fills | Few or no overflow chains |
| Resizing needs **rehashing everything** | Only **one bucket is split** at a time |
| Simple, no extra structure | Needs a **directory** (or split pointer) |
| Good when the number of keys is known | Good when the number of keys changes |
| Wastes space or overflows | Uses space efficiently |

*In short:* **Static = fixed buckets, overflow when full. Dynamic = buckets split and grow with the data, using a directory of leading bits.**
