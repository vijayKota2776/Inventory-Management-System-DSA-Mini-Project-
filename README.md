# Inventory Management System — DSA Mini Project

[![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg?logo=c%2B%2B)](https://isocpp.org/)
[![DSA](https://img.shields.io/badge/Data%20Structures-Dynamic%20Array%20%7C%20Binary%20Search%20%7C%20Prefix%20Sum-cyan.svg)]()
[![Platform](https://img.shields.io/badge/Platform-macOS%20%7C%20Linux%20%7C%20Windows-brightgreen.svg)]()
[![License](https://img.shields.io/badge/License-MIT-green.svg)]()

> A high-performance, educational Data Structures and Algorithms (DSA) mini project demonstrating **Vector (Dynamic Arrays)**, **Ordered Insertion**, **Logarithmic Binary Search**, and **Prefix Sum Range Queries** in C++17, accompanied by an interactive developer documentation & visualizer website.

---

## 1. Project Overview & Objectives

Traditional introductory inventory applications rely on naive CRUD operations and linear searches ($O(n)$) or repeat linear summation loops every time stock totals or range summaries are queried. For large warehouse inventories and e-commerce catalogs with millions of items, linear approaches degrade performance severely.

### Objectives
1. **Algorithmic Rigor:** Demonstrate real Data Structures & Algorithms instead of basic CRUD.
2. **Logarithmic Product Search:** Guarantee $O(\log n)$ product lookups using custom Binary Search over sorted Product IDs.
3. **Instant Aggregations:** Deliver $O(1)$ whole-inventory stock totals and $O(\log n)$ arbitrary ID range queries using **Prefix Sum Arrays**.
4. **Data Integrity:** Prevent duplicate Product IDs, reject negative stock mutations, handle zero-quantity items safely, and validate all user inputs.
5. **Viva-Ready Documentation:** Provide a full responsive documentation website with step-by-step visualizers and 35+ defense questions.

---

## 2. Core Features

- **Ordered Insertion (`addProduct`):** Inserts new products into their exact sorted slot by Product ID in $O(\log n)$ search + $O(n)$ element shifting.
- **Duplicate Prevention:** Prevents duplicate Product IDs via fast logarithmic pre-checks.
- **Remove Product (`removeProduct`):** Removes products by ID, shifts vector elements in $O(n)$, rebuilds the prefix sum array, and synchronizes persistent storage.
- **Binary Search (`searchProduct`):** Iteratively halves search intervals to locate SKUs in $O(\log n)$ time and $O(1)$ auxiliary space.
- **Stock Updates (`updateStockDirect`):** Intuitive stock management allowing users to add, deduct, or set exact quantities while preventing negative stock balances.
- **Total Stock Calculation (`getTotalStock`):** Evaluates total stock across all products in $O(1)$ time via `prefixSum.back()`.
- **Arbitrary Range Stock Query (`getRangeStock`):** Uses `lower_bound` and `upper_bound` with Prefix Sum subtraction:
  $$\text{RangeSum} = \text{prefix}[R + 1] - \text{prefix}[L]$$
  Missing IDs within the range contribute zero stock automatically.
- **Automatic File Persistence:** Automatically loads inventory from `inventory_data.txt` on startup and persists all mutations immediately to disk.
- **Input Error Handling:** Robust against invalid menu inputs, negative numbers, inverted range boundaries, and empty inventory edge cases.

---

## 3. Data Structures & Algorithms (DSA) Architecture

### A. Vector / Dynamic Array (`std::vector<Product>`)
- **Contiguous Heap Storage:** Elements reside adjacent to one another in memory, allowing $O(1)$ random indexing (`arr[i]`).
- **Dynamic Growth:** Overcomes static array limitations through geometric doubling ($1 \to 2 \to 4 \to 8 \dots$) when capacity is reached, yielding an amortized $O(1)$ insertion cost at the tail.
- **Cache Locality:** Contiguous memory layout maximizes CPU L1/L2 cache line hits during linear traversals and display operations.

### B. Product Struct
```cpp
struct Product {
    int id;           // Primary Key (Unique Identifier)
    std::string name; // Human-readable product descriptor
    int quantity;     // Stock quantity (always >= 0)

    Product(int p_id = 0, const std::string& p_name = "", int p_qty = 0)
        : id(p_id), name(p_name), quantity(p_qty) {}
};
```
In C++, a `struct` is identical to a `class` except members default to `public`. It bundles logically related properties into a single data entity.

### C. Binary Search Algorithm
Employed for product search and boundary identification:
```cpp
int binarySearch(int targetId) const {
    if (products.empty()) return -1;
    int left = 0, right = static_cast<int>(products.size()) - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2; // Avoids 32-bit integer overflow

        if (products[mid].id == targetId)
            return mid;
        else if (products[mid].id < targetId)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return -1;
}
```
- **Best Case:** $O(1)$ (target matches middle element on first iteration).
- **Average Case:** $O(\log n)$.
- **Worst Case:** $O(\log n)$.
- **Auxiliary Space:** $O(1)$ iterative memory.

### D. Prefix Sum Array
A 1D auxiliary array `prefixSum` of size $N + 1$ where:
$$\text{prefix}[0] = 0$$
$$\text{prefix}[i] = \text{prefix}[i - 1] + \text{quantity}[i - 1] \quad (1 \le i \le N)$$

#### Why the leading zero?
The leading zero ($\text{prefix}[0] = 0$) handles range queries beginning at the first product ($L = 0$) uniformly:
$$\text{RangeSum}(0, R) = \text{prefix}[R + 1] - \text{prefix}[0] = \text{prefix}[R + 1] - 0$$
No special conditional branching is required.

---

## 4. Complexity Analysis

| Operation | Algorithm / Mechanism | Time Complexity | Space Complexity | Technical Explanation |
| :--- | :--- | :---: | :---: | :--- |
| **Add Product** | Binary Search + Vector Insert | $O(n)$ | $O(1)$ | $O(\log n)$ to find slot; $O(n)$ to shift elements right; $O(n)$ to rebuild prefix. |
| **Remove Product** | Binary Search + Vector Erase | $O(n)$ | $O(1)$ | $O(\log n)$ to find product; $O(n)$ to shift elements left; $O(n)$ to rebuild prefix. |
| **Search Product** | Custom Binary Search | $O(\log n)$ | $O(1)$ | Iteratively halves the search interval until target is found or boundaries cross. |
| **Update Stock** | Binary Search + Prefix Sync | $O(n)$ | $O(1)$ | $O(\log n)$ lookup; $O(1)$ value mutation; $O(n)$ single-pass prefix sum rebuild. |
| **Display All** | Linear Traversal | $O(n)$ | $O(1)$ | Formats and outputs all $N$ records to standard output. |
| **Total Stock** | Direct Vector Access | $O(1)$ | $O(1)$ | Directly returns precomputed `prefixSum.back()`. |
| **Range Stock Query** | Boundary Binary Search + Prefix Diff | $O(\log n)$ | $O(1)$ | 2 $\times$ binary searches ($O(\log n)$) + $O(1)$ prefix subtraction: $\text{prefix}[R+1] - \text{prefix}[L]$. |
| **Prefix Construction**| Running Accumulation | $O(n)$ | $O(n)$ | Single pass over $N$ items storing cumulative sums in array of size $N + 1$. |

---

## 5. Project Directory Structure

```text
inventory-management-dsa/
│
├── cpp/
│   └── main.cpp          # Full C++17 menu-driven inventory application
│
├── docs/
│   ├── index.html        # Interactive educational documentation & visualizer
│   ├── style.css         # Dark engineering developer dashboard styling
│   └── script.js         # Interactive simulations, step-by-step visualizers & 35+ Viva FAQs
│
├── inventory_data.txt    # Persistent inventory database file
├── .gitignore            # Git ignore file for binaries and system files
└── README.md             # Comprehensive project documentation & viva guide
```

---

## 6. Compilation & Execution Instructions

### Prerequisites
- Any modern C++ compiler supporting C++17 (e.g., `g++` 7+, `clang++` 5+, or MSVC 2017+).

### Step 1: Compile the C++ Program
Open a terminal in the root directory and execute:
```bash
g++ -std=c++17 -Wall -Wextra cpp/main.cpp -o inventory
```

### Step 2: Run the Executable
```bash
./inventory
```
*(On Windows PowerShell / CMD: `inventory.exe`)*

### Example Terminal Interaction
```text
===============================================================
                  INVENTORY MANAGEMENT SYSTEM                  
===============================================================

------------------------- MENU --------------------------------
  1. Add New Product                                           
  2. Remove Product                                            
  3. Search Product by ID                                      
  4. Update Stock Quantity                                     
  5. Display All Products                                      
  6. Calculate Total Stock                                     
  7. Calculate Stock in ID Range                               
  0. Exit Application                                          
---------------------------------------------------------------
 Enter your choice [0-7]: 5

======================================================================
                     CURRENT PRODUCT INVENTORY                        
======================================================================
#     Product ID    Product Name                Quantity    Status
----------------------------------------------------------------------
1     101           Mechanical Keyboard         25          IN STOCK
2     102           Wireless Mouse              50          IN STOCK
3     103           USB-C Hub                   12          IN STOCK
----------------------------------------------------------------------
 Total Products: 3
======================================================================
```

---

## 7. How to Open the Documentation Website

The documentation and interactive algorithm companion is completely standalone (zero external libraries, CDNs, or build tools required).

### Option A: Open directly in your browser
- Simply double-click `docs/index.html` in your file explorer.
- Or on macOS terminal:
  ```bash
  open docs/index.html
  ```
- Or on Linux:
  ```bash
  xdg-open docs/index.html
  ```
- Or on Windows:
  ```cmd
  start docs/index.html
  ```

### Option B: Local Python HTTP Server (Optional)
```bash
python3 -m http.server 8000 --directory docs
```
Then navigate to `http://localhost:8000` in any web browser.

---

## 8. Real-World Applications

1. **Database Indexing:** B-Tree and B+ Tree leaf pages in relational databases (MySQL, PostgreSQL) maintain sorted keys to execute binary search within disk pages in $O(\log n)$.
2. **Financial Analytics:** Ledgers and trade exchanges store cumulative trade volumes across timestamps to evaluate turnover between arbitrary dates in $O(1)$ time.
3. **Warehouse Bin Allocation:** Large fulfillment centers organize inventory by aisle and bin ranges. Boundary binary searches determine total goods located within specific storage zones.
4. **Computer Vision & Graphics:** Summed-Area Tables (2D prefix sums) compute box blur filters and integral images in constant time per pixel.

---

## 9. Limitations & Future Improvements

| Current Implementation | Limitations | Proposed Advanced Enhancement |
| :--- | :--- | :--- |
| **Ordered Vector** | Insertion and deletion take $O(n)$ due to element shifting. | **Self-Balancing BST (AVL / Red-Black Tree):** Yields $O(\log n)$ insertion, deletion, and search. |
| **Prefix Sum Array** | Point updates require $O(n)$ prefix array reconstruction. | **Fenwick Tree (Binary Indexed Tree) / Segment Tree:** Enables both point updates and range queries in $O(\log n)$ time. |
| **In-Memory Storage** | Data resets upon process termination. | **File I/O Serialization:** Append-only log (WAL) or JSON/CSV persistence. |

---

## 10. Viva Preparation Highlights

The included documentation website contains an interactive accordion with **35+ questions and answers** covering:
- **Vector & Memory:** Dynamic heap allocation, capacity doubling, size vs capacity, random access arithmetic.
- **Struct vs Class:** Invariant enforcement, public vs private default access, POD data structures.
- **Binary Search:** Integer overflow prevention (`left + (right - left)/2`), termination conditions, STL bounds.
- **Prefix Sum:** Range formula derivation, zero base requirement, performance tradeoffs.
- **Complexity Defenses:** Proof of operation bounds and worst/average case scenarios.

---

## Author & Repository
- **Author:** Vijay Kota
- **GitHub Repository:** [https://github.com/vijayKota2776/Inventory-Management-System-DSA-Mini-Project-.git](https://github.com/vijayKota2776/Inventory-Management-System-DSA-Mini-Project-.git)
- **Academic Purpose:** College-level Data Structures and Algorithms (DSA) Mini Project & Viva Demonstration.
