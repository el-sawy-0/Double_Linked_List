# Doubly Linked List (DLL) Implementation

This repository contains a robust and highly optimized implementation of a **Doubly Linked List (DLL)** in C++. The project covers fundamental pointer manipulations, structured memory management, and several complex data structure operations often found in technical interviews and competitive programming.

## 🛠 implemented Features

### 1. Basic & Structured Operations
* **Insertion:** `insert_front(val)`, `insert_last(val)` (optimized via tail pointer), `insert_at(index, val)`, and `insert_sorted(val)`.
* **Deletion:** `delete_front()`, `delete_last()`, and `delete_at(index)`.
* **Search & Access:** `find(val)`, `contains(val)`, `get(index)`, `size()`, and `is_empty()`.
* **Traversals:** Standard forward `print()` and backward `print_reversed()`.

### 2. Advanced Algorithms (Dr. Mostafa Saad Homework Specials 🧠)
* **Key-Based Eviction:** `delete_node_with_key(val)` and `delete_all_nodes_with_key(val)`.
* **Position-Based Purging:** `Delete_Even_pos()` and `Delete_ODD_pos()` (uses a smart placeholder/dummy node technique).
* **Structural Manipulations:** * `reverse()` in-place by swapping structural links.
  * `swap_K_nodes(k)` covering boundary conditions, node isolation, and adjacent edge cases safely.
* **Analysis & Merging:** * Multiple middle-finding strategies (`find_middle` using size, `find_mid` with convergence, and `find_mid2` using Fast/Slow pointers).
  * An iterative `is_palindrom()` tracking concurrently from both ends.
  * `merge_2sorted_lists(other)` for merging lists in-place.

---

## 📊 Complexity Analysis

| Operation | Time Complexity | Space Complexity | Notes |
| :--- | :--- | :--- | :--- |
| `insert_front` / `insert_last` | $O(1)$ | $O(1)$ | Instant access via `head` and `tail` pointers. |
| `delete_front` / `delete_last` | $O(1)$ | $O(1)$ | Clean pointer redirection via backward tracking. |
| `insert_sorted` | $O(n)$ | $O(1)$ | Linear scan to maintain order in the worst case. |
| `delete_all_nodes_with_key` | $O(n)$ | $O(1)$ | Single pass node purging and connection repair. |
| `delete_duplicates` | $O(n^2)$ | $O(1)$ | In-place nested safety iteration to clean duplicates. |
| `swap_K_nodes` | $O(k)$ | $O(1)$ | Scans up to $k$ positions, then re-links in $O(1)$. |
| `reverse` | $O(n)$ | $O(1)$ | Structural in-place link swapping. |
| `is_palindrom` | $O(n)$ | $O(1)$ | Two-pointer convergence from both ends simultaneously. |
| `find_mid2` (Fast/Slow) | $O(n)$ | $O(1)$ | Forward-only single pass exploration without using length. |
| `merge_2sorted_lists` | $O(\min(n, m))$ | $O(1)$ | In-place weaving without generating extra nodes. |

---

## 🛠 Technical Notes & Best Practices Used
* **Uniform Initialization:** Applied modern C++ constructs like `int data {};` to avoid garbage values.
* **Memory Management:** Class destructor safely deallocates all heap-allocated nodes sequentially to prevent memory leaks.
* **Encapsulation:** Internal structural adjustments are isolated inside `private` helper functions (`link`, `embed_after`, `delete_and_link`).

## 🎓 Credits
Special thanks to **Dr. Mostafa Saad** for the advanced, challenging homework problems that pushed the design boundaries of this implementation.

## ✍️ Author
**ELSAWY**
* Computer Science Student
