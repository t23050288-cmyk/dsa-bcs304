# Data Structures and Applications (BCS304) — VTU Important Questions

This repo has **exam-ready, structured answers** for VTU 3rd semester "Data Structures
and Applications" (BCS304, 2025 Scheme).

Source material: 8 previous-year BCS304 papers (Dec 2023 → Dec 2025, + Model Paper)
+ the official class notes (vtucode.in). Notes used as reference, not copied
word-for-word — answers are written to be easy, understandable, and sufficient for
full marks at a 3rd sem level. Language used for all programs: **C** (this course is
in C, not Java — different subject from the `oops` repo).

## ⚠️ Syllabus flag — read before studying (Module 1)

Several previous-year questions ask about **Pattern Matching / KMP algorithm** and
**string handling functions** (compare/concatenate/reverse strings). Neither topic is
explicitly named in the new 5-module 2025-scheme syllabus for BCS304 — they were part
of the *old* syllabus's Module 1. They're included in Module 1 (since they show up
repeatedly in PYQs), but **verify with your professor** whether they're still
examinable.

## How every answer is structured

For every concept/question:

1. **Definition** — one or two lines, exam-safe.
2. **Points** — 5 to 10 easy bullet points explaining it.
3. **Syntax** — wherever applicable.
4. **Easiest Program** — a clean, complete, working C solution.
5. **Smallest Program** — the shortest valid version that still answers the question.

All standalone `.c` programs in this repo have been **compiled and run** (via `gcc`)
to confirm they work correctly before being added.

## Contents

### Module 1 — Introduction to Data Structures, Arrays, Structures & Sparse Matrices

| Format | Where |
|---|---|
| **Question-Answer** (each question exactly as in the IMP PDF, answer below it) | [Module1-Question-Answers/](Module1-Question-Answers/) — 8 files, one per paper |
| **Topic-organized** (by concept, with question-mapping index) | [Module1-DataStructures-Intro/](Module1-DataStructures-Intro/) — 8 files + `programs/` |
| **Definitions Cheat Sheet** (every term, one-line summaries at the end) | [Module1-Definitions-CheatSheet.md](Module1-Definitions-CheatSheet.md) |

Topic files: [01-Data-Structures-Intro-Classification.md](Module1-DataStructures-Intro/01-Data-Structures-Intro-Classification.md) ·
[02-Pointers-and-Dynamic-Memory-Allocation.md](Module1-DataStructures-Intro/02-Pointers-and-Dynamic-Memory-Allocation.md) ·
[03-Arrays-in-C.md](Module1-DataStructures-Intro/03-Arrays-in-C.md) ·
[04-Structures-and-Unions.md](Module1-DataStructures-Intro/04-Structures-and-Unions.md) ·
[05-Polynomials.md](Module1-DataStructures-Intro/05-Polynomials.md) ·
[06-Sparse-Matrices.md](Module1-DataStructures-Intro/06-Sparse-Matrices.md) ·
[07-Pattern-Matching-and-Strings.md](Module1-DataStructures-Intro/07-Pattern-Matching-and-Strings.md) ⚠️ ·
[08-Question-Mapping-Index.md](Module1-DataStructures-Intro/08-Question-Mapping-Index.md)

### Module 2 — Stacks, Stack Applications & Queues (linear)

| Format | Where |
|---|---|
| **Question-Answer** (each question exactly as in the IMP PDF, answer below it) | [Module2-Question-Answers/](Module2-Question-Answers/) — 8 files, one per paper |
| **Topic-organized** (by concept, with question-mapping index) | [Module2-Stacks-Queues/](Module2-Stacks-Queues/) — 6 files + `programs/` |
| **Definitions Cheat Sheet** (every term, one-line summaries at the end) | [Module2-Definitions-CheatSheet.md](Module2-Definitions-CheatSheet.md) |

Topic files: [01-Stack-Definition-ADT-Operations.md](Module2-Stacks-Queues/01-Stack-Definition-ADT-Operations.md) ·
[02-Array-Representation-of-Stack.md](Module2-Stacks-Queues/02-Array-Representation-of-Stack.md) ·
[03-Stack-Applications-Polish-Notation.md](Module2-Stacks-Queues/03-Stack-Applications-Polish-Notation.md) ·
[04-Evaluation-of-Postfix-Expression.md](Module2-Stacks-Queues/04-Evaluation-of-Postfix-Expression.md) ·
[05-Queue-Definition-Array-Representation.md](Module2-Stacks-Queues/05-Queue-Definition-Array-Representation.md) ·
[06-Question-Mapping-Index.md](Module2-Stacks-Queues/06-Question-Mapping-Index.md)

### Module 3 — Circular Queues, Multiple Stacks/Queues & Linked Lists

| Format | Where |
|---|---|
| **Question-Answer** (each question exactly as in the IMP PDF, answer below it) | [Module3-Question-Answers/](Module3-Question-Answers/) — 8 files, one per paper |
| **Topic-organized** (by concept, with question-mapping index) | [Module3-CircularQueues-LinkedLists/](Module3-CircularQueues-LinkedLists/) — 10 files + 9 verified C programs |
| **Definitions Cheat Sheet** (every term, one-line summaries at the end) | [Module3-Definitions-CheatSheet.md](Module3-Definitions-CheatSheet.md) |

Topic files: [01-Circular-Queues.md](Module3-CircularQueues-LinkedLists/01-Circular-Queues.md) ·
[02-Multiple-Stacks-and-Queues.md](Module3-CircularQueues-LinkedLists/02-Multiple-Stacks-and-Queues.md) ·
[03-Singly-Linked-Lists.md](Module3-CircularQueues-LinkedLists/03-Singly-Linked-Lists.md) ·
[04-SLL-Additional-Operations.md](Module3-CircularQueues-LinkedLists/04-SLL-Additional-Operations.md) ·
[05-Linked-Stacks-and-Queues.md](Module3-CircularQueues-LinkedLists/05-Linked-Stacks-and-Queues.md) ·
[06-Polynomials-Linked-List.md](Module3-CircularQueues-LinkedLists/06-Polynomials-Linked-List.md) ·
[07-Sparse-Matrix-Linked-Representation.md](Module3-CircularQueues-LinkedLists/07-Sparse-Matrix-Linked-Representation.md) ·
[08-Doubly-Linked-List.md](Module3-CircularQueues-LinkedLists/08-Doubly-Linked-List.md) ·
[09-Circular-Linked-List.md](Module3-CircularQueues-LinkedLists/09-Circular-Linked-List.md) ·
[10-Question-Mapping-Index.md](Module3-CircularQueues-LinkedLists/10-Question-Mapping-Index.md)

Covers: circular queues (why needed + operations + dynamic arrays), multiple
stacks and queues, singly linked lists (insert/delete front and end, search,
invert, concatenate, delete-by-value), linked stacks and queues, polynomial
addition using linked lists, sparse matrix linked representation, doubly
linked lists, circular linked lists. All 9 programs compiled and run with
verified output before being added.

### Module 4 - Trees, Binary Trees, Threaded Trees and Binary Search Trees

| Format | Where |
|---|---|
| **Question-Answer** (by paper, only the Module 4 questions of each paper) | [Module4-Question-Answers/](Module4-Question-Answers/) - 8 files, one per paper |
| **Topic-organized** (by syllabus topic, with question-mapping index) | [Module4-Trees/](Module4-Trees/) - 8 files + `programs/` |
| **Definitions Cheat Sheet** | [Module4-Definitions-CheatSheet.md](Module4-Definitions-CheatSheet.md) |

Topic files: [01-Tree-Terminology-Binary-Trees-Properties.md](Module4-Trees/01-Tree-Terminology-Binary-Trees-Properties.md) .
[02-Binary-Tree-Representation.md](Module4-Trees/02-Binary-Tree-Representation.md) .
[03-Binary-Tree-Traversals.md](Module4-Trees/03-Binary-Tree-Traversals.md) .
[04-Threaded-Binary-Trees.md](Module4-Trees/04-Threaded-Binary-Trees.md) .
[05-Binary-Search-Trees.md](Module4-Trees/05-Binary-Search-Trees.md) .
[06-Forests-Selection-Trees-Disjoint-Sets.md](Module4-Trees/06-Forests-Selection-Trees-Disjoint-Sets.md) .
[07-Question-Mapping-Index.md](Module4-Trees/07-Question-Mapping-Index.md) .
[08-Extra-Tree-Topics.md](Module4-Trees/08-Extra-Tree-Topics.md)

Covers: tree terminology, binary tree properties, full and complete trees, array and linked
representation, all four traversals with recursive C functions, threaded binary trees, binary
search tree insert, search and delete, counting binary trees, forests to binary trees,
selection trees, disjoint sets with weighted union and collapsing find, extended binary trees,
iterative inorder and threaded insertion. Every traversal, BST, forest and winner-tree result
was computed by code and cross-checked.

### Module 5 - Graphs, Hashing and Priority Queues

| Format | Where |
|---|---|
| **Question-Answer** (by paper, only the Module 5 questions of each paper) | [Module5-Question-Answers/](Module5-Question-Answers/) - 8 files, one per paper |
| **Topic-organized** (by syllabus topic, with question-mapping index) | [Module5-Graphs-Hashing-PQ/](Module5-Graphs-Hashing-PQ/) - 6 files + `programs/` |
| **Definitions Cheat Sheet** | [Module5-Definitions-CheatSheet.md](Module5-Definitions-CheatSheet.md) |

Topic files: [01-Graph-ADT-Terminology-Representation.md](Module5-Graphs-Hashing-PQ/01-Graph-ADT-Terminology-Representation.md) .
[02-Elementary-Graph-Operations-BFS-DFS.md](Module5-Graphs-Hashing-PQ/02-Elementary-Graph-Operations-BFS-DFS.md) .
[03-Hashing-Functions-Collision-Static-Dynamic.md](Module5-Graphs-Hashing-PQ/03-Hashing-Functions-Collision-Static-Dynamic.md) .
[04-Priority-Queues-Leftist-Trees.md](Module5-Graphs-Hashing-PQ/04-Priority-Queues-Leftist-Trees.md) .
[05-Optimal-Binary-Search-Tree.md](Module5-Graphs-Hashing-PQ/05-Optimal-Binary-Search-Tree.md) .
[06-Question-Mapping-Index.md](Module5-Graphs-Hashing-PQ/06-Question-Mapping-Index.md)

Covers: graph terminology, graph ADT, adjacency matrix and list, graph versus tree, BFS and DFS
with C functions, hash functions, collision, linear probing, chaining, static and dynamic
(extendible) hashing, priority queues and max heap, double ended priority queue, leftist trees
(HBLT, WBLT, meld), optimal binary search tree. Linear probing tables, BFS and DFS orders,
leftist melds and optimal BST costs were all computed by code and cross-checked.

### DSA Assignment 1 (college assignment, 10 questions, Module 1 to 2.5)

| File | Covers |
|---|---|
| [DSA-Assignment-1/DSA-Assignment-1.md](DSA-Assignment-1/DSA-Assignment-1.md) | Data structure classification, pointers + malloc/calloc/realloc/free, structure vs union, triplet representation, sparse matrix transpose, stack operations, infix to postfix (3 expressions with stack tables), postfix evaluation, array queue, two stacks in one array |
| [DSA-Assignment-1/programs/](DSA-Assignment-1/programs/) | 9 C programs, all compiled and run |

## Why three formats

- **Question-Answer** files let you revise **by paper** — exact wording from the
  IMP PDF, answer immediately below.
- **Topic-organized** files let you revise **by concept** — no duplicate answers
  across papers that ask the same thing differently, plus every runnable program.
- The **Cheat Sheet** is the fastest pre-exam skim — every term's definition in
  one place, with a one-line summary table at the end for quick recall.

All five modules are complete.
