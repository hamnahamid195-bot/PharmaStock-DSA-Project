# PharmaStock

**CS2003 – Data Structures & Business Applications – Capstone Project**

PharmaStock is a console (text-based) program for a small chain of pharmacies. It keeps track of medicines, takes customer orders, decides which order should be served first, and shows the shortest road route to deliver each order.

The main goal of this project is not fancy screens. It is to show that we understand **data structures and algorithms** and can use them to solve a real business problem.

---

## 1. Group Members

| Name | Roll No. | Part of the code we explain in the viva |
|------|----------|------------------------------------------|
| Aleena | 24i-5146 | `MedicineList` (dynamic array) and `OrderQueue` (circular queue) |
| Saleha | 24i-5025 | `OrderMinHeap` (priority orders) |
| Hamna | 24i-5079 | `PharmacyGraph` (BFS, DFS, Dijkstra) |
| Maria | 24i-5122 | Searching, sorting, benchmark and the menu in `main` |

---

## 2. The Business Problem (in simple words)

Imagine a pharmacy company with a main pharmacy and four branches. Every day it must:

1. **Keep a list of medicines** and how many are left in stock.
2. **Take orders** from customers. Most orders are normal, but some are emergencies (for example, a patient who needs medicine right now).
3. **Serve the right order first.** Emergency orders must go before normal ones. Normal orders are served in the order they arrived (first come, first served).
4. **Deliver the medicine** to the right branch by the shortest road.
5. **Find medicines quickly** and keep the list sorted.

PharmaStock does all five jobs.

---

## 3. How to Build and Run

You need a C++ compiler (for example g++).

```
g++ -std=c++11 -O2 -o pharmastock PharmaStock.cpp
./pharmastock
```

On Windows the program is started with `pharmastock.exe`.

When the program starts, three medicines are already stored so you can try it immediately:

| ID | Name | Quantity | Price |
|----|------|----------|-------|
| 103 | Augmentin | 20 | 120 |
| 101 | Panadol | 50 | 25 |
| 102 | Brufen | 30 | 40 |

---

## 4. The Menu (what each option does)

| Option | What it does | Data structure / algorithm used |
|--------|--------------|----------------------------------|
| 1 | Add a new medicine (ID, name, quantity, price) | Dynamic array |
| 2 | Show all medicines | Dynamic array |
| 3 | Restock a medicine (add more quantity) | Dynamic array + linear search |
| 4 | Search a medicine by ID | Linear search |
| 5 | Search a medicine by ID (faster way) | Insertion sort + recursive binary search |
| 6 | Sort medicines by name | Bubble sort |
| 7 | Add a **normal** order | Circular queue |
| 8 | Add a **priority** order (1 = Emergency, 2 = High, 3 = Medium) | Min-heap |
| 9 | Show waiting normal orders | Circular queue |
| 10 | **Process the next order** (priority first, then normal), reduce stock, show delivery route | Heap + queue + Dijkstra |
| 11 | Pharmacy map: show matrix, BFS, DFS, shortest routes | Graph (adjacency matrix) |
| 12 | Sorting benchmark (compare three sorting methods) | Bubble, insertion, merge sort |
| 0 | Exit | – |

---

## 5. The Data Structures Explained Simply

The project covers all four modules of the course. Below, each structure is explained with an everyday example.

### Module 1 – Linear Structures

**Dynamic Array (`MedicineList`)**
Think of a shelf with 5 slots. When all slots are full, we buy a shelf that is twice as big and move everything over. That is exactly what the code does: it starts with room for 5 medicines and doubles the space when it gets full. Adding a medicine is fast. *We use it to store all medicines.*

**Circular Queue (`OrderQueue`)**
A queue is like a line at a shop: the first person to arrive is served first. "Circular" means that when we reach the end of the array we go back to the start, so no space is wasted. *We use it for normal orders (first come, first served).*

### Module 2 – Hierarchical Structures

**Min-Heap (`OrderMinHeap`)**
A heap is like a hospital emergency room: the most serious patient is seen first, no matter when they arrived. In our heap, the order with the smallest priority number (1 = Emergency) always comes out first. If two orders have the same priority, the one placed earlier (smaller order ID) goes first. *We use it for priority orders.*
A heap keeps this order without sorting the whole list every time, which makes it fast.

### Module 3 – Graph Algorithms

**Graph with Adjacency Matrix (`PharmacyGraph`)**
A graph is a map. Each pharmacy location is a point and each road is a line with a distance. The adjacency matrix is a small table: the number in row A and column B is the road distance between A and B (0 means there is no direct road).

Our map has 5 locations and 7 roads (distances in km):

Roads (distance in km):

```
Main Pharmacy  <-> North Branch   : 4
Main Pharmacy  <-> South Branch   : 2
North Branch   <-> South Branch   : 1
North Branch   <-> Central Store  : 5
South Branch   <-> Central Store  : 8
South Branch   <-> East Branch    : 10
Central Store  <-> East Branch    : 2
```

| Location number | Name |
|-----------------|------|
| 0 | Main Pharmacy |
| 1 | North Branch |
| 2 | South Branch |
| 3 | Central Store |
| 4 | East Branch |

* **BFS (Breadth-First Search):** visits places level by level, like ripples in water. It first visits everything one road away, then two roads away, and so on.
* **DFS (Depth-First Search):** goes as far as it can down one path, then comes back and tries another. It is written with recursion.
* **Dijkstra's algorithm:** finds the **shortest** route from one place to all others. It always picks the closest unvisited place next and checks if going through it makes other places closer. We also remember where each route came from, so we can print the full path (for example *Main Pharmacy -> South Branch -> North Branch*).

### Module 4 – Data Processing and Efficiency

**Linear Search:** checks medicines one by one from the start until it finds the ID. Simple, but slow for big lists.

**Binary Search (recursive):** works on a *sorted* list. It looks at the middle, decides if the answer is on the left or right half, and repeats on that half. It is like finding a word in a dictionary. Because it needs a sorted list, the program first sorts the medicines by ID.

**Sorting algorithms**

| Sort | How it works (simple) | Speed |
|------|------------------------|-------|
| Bubble sort | Compares neighbours and swaps them if they are in the wrong order, again and again | Slow (O(n²)) |
| Insertion sort | Takes each item and slides it into the right place among the items before it | Slow (O(n²)) but fast for small lists |
| Merge sort (recursive) | Splits the list in half, sorts each half, then merges the two sorted halves | Fast (O(n log n)) |

**Recursion** means a function that calls itself on a smaller problem. We use it in merge sort, binary search, DFS and when printing the delivery path.

**Benchmark (option 12):** creates random numbers (1,000, 5,000 and 20,000 of them), sorts each set with the three methods, measures the time with `<chrono>` and prints a table. Example result (times change from computer to computer):

| Size | Bubble (ms) | Insertion (ms) | Merge (ms) |
|------|-------------|----------------|------------|
| 1,000 | about 2 | about 0.1 | about 0.07 |
| 5,000 | about 50 | about 2.3 | about 0.5 |
| 20,000 | about 1,000 | about 37 | about 2 |

This clearly shows that merge sort stays fast as the data grows while bubble sort becomes very slow.

---

## 6. How the Whole System Works Together

```
Add medicine ---> [Dynamic Array] <--- search (linear / binary), sort (bubble / insertion)

Normal order   ---> [Circular Queue] ---\
                                          >--- Option 10: Process next order
Priority order ---> [Min-Heap]       ---/       1. Take from the heap first; if it is empty, from the queue
                                                2. Reduce the medicine stock in the array
                                                3. Find the shortest route with Dijkstra on the [Graph]
```

### Example walkthrough

1. A customer orders 2 Brufen to be delivered to the East Branch as an **emergency** (option 8, priority 1).
2. Another customer orders 5 Panadol as a **normal** order (option 7).
3. We choose option 10. The heap gives the emergency order first.
4. The stock of Brufen goes from 30 to 28.
5. The program prints the route:
   `Main Pharmacy -> South Branch -> North Branch -> Central Store -> East Branch (10 km)`
6. We choose option 10 again. Now the normal order is processed and the Panadol stock is reduced by 5.

---

## 7. Safety Checks in the Program

* If you type letters when a number is expected, the program asks again instead of crashing.
* Medicine IDs and names cannot be repeated.
* Quantity and price cannot be negative.
* An order is rejected if the medicine does not exist, the quantity is less than 1, the location is not 0–4, or the priority is not 1–3.
* If the stock is not enough, the program says so and the order is not fulfilled.
* Names can have more than one word (for example *Vitamin C*), but the medicine name in an order must be typed exactly the same, including capital letters.

---

## 8. Complexity Summary (n = number of items, V = number of locations)

| Operation | Time |
|-----------|------|
| Add medicine (dynamic array) | O(1) on average |
| Queue add / remove | O(1) |
| Heap insert / remove most urgent | O(log n) |
| Linear search | O(n) |
| Binary search | O(log n) |
| Bubble / insertion sort | O(n²) |
| Merge sort | O(n log n) |
| BFS / DFS (matrix) | O(V²) |
| Dijkstra (matrix, simple version) | O(V²) |

---

## 9. Why We Chose These Structures (and Left Out Others)

We chose the structures that make sense for a pharmacy system.

* **Queue for normal orders:** fairness, first come first served.
* **Min-heap for priority orders:** emergencies must jump the line, and a heap finds the most urgent order quickly.
* **Dynamic array for medicines:** the number of medicines grows over time, and an array is simple and quick to read.
* **Adjacency matrix:** the map has only 5 locations with several roads, so a table is simple and easy to read.
* **Dijkstra:** all distances are positive, so it is the right and fastest choice for shortest routes.

Topics we did **not** implement, and why:

* **Stack:** our system has no undo feature, so a stack has no natural job here.
* **Linked list:** the dynamic array already stores our records well, and we do not insert or delete in the middle.
* **BST / AVL / B-Tree:** medicines are searched by ID in a small list. A sorted array with binary search is enough. A balanced tree would be useful only for a much larger, changing data set.
* **Bellman-Ford:** only needed when roads can have negative distances, which is not possible here.
* **Minimum Spanning Tree (Prim / Kruskal):** our problem is the shortest route between two points, not building the cheapest road network to connect all branches.

---

## 10. Limitations and Future Improvements

**Current limitations**
* Data is kept in memory only. When the program closes, everything is lost.
* The queue and the heap hold at most 100 orders each.
* An order reduces stock only when it is processed, and each order is for one medicine.
* If the stock is not enough when an order is processed, the order is not kept.
* The map is fixed (5 locations).

**Ideas for the future**
* Save and load data from a file.
* Add a balanced tree (AVL) for very large medicine lists.
* Allow several medicines in one order.
* Add or change roads while the program is running.
* Use a heap inside Dijkstra for large maps.

---

## 11. Project Files

| File | Contents |
|------|----------|
| `PharmaStock.cpp` | Complete source code (all classes, algorithms and the menu) |
| `README.md` | This document |

The code is arranged in this order: helper functions for safe input, `MedicineList`, `OrderQueue`, `OrderMinHeap`, `PharmacyGraph`, the sorting benchmark, and finally the menu and `main`.
