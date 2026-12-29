# Detailed Design Document: `SBTreeT<T>`

---

## 1. Class Overview & Architectural Goals

The `SBTreeT<T>` class is a **self-balancing binary search tree** of unique values of any ordered type, implemented as an **AVL tree**. It is the template counterpart of [`SBTree`](SBTree_SDD.md) and has the same public operations.

### Key Architectural Characteristics
* **Tree Type:** AVL tree. The heights of any node's two subtrees differ by at most 1, so search, insert and remove use $O(\log n)$ comparisons even for sorted input.
* **Underlying Storage:** Heap-allocated `tagBTreeNodeT<T>` nodes linked by raw pointers and owned by the tree.
* **Balance Tracking:** Each node caches its subtree height (`m_iHeight`), so a balance check is $O(1)$.
* **Ordering:** Only `operator<` is used. Two values are duplicates when neither is less than the other.
* **Duplicates:** Not stored. Inserting an equivalent value keeps the original.
* **Copying:** Copy construction and copy assignment are deleted, which prevents two trees from owning the same nodes.
* **Header-Only:** `SBTreeT.h` holds the declarations and includes `SBTreeT.hpp`, which holds the implementation.

### Requirements on `T`

| Requirement | Used By |
| :--- | :--- |
| Copy constructor | `insert()`, which copies the value into a new node |
| `operator<`, callable on `const` objects and defining a strict weak ordering | `insert()`, `search()`, `remove()` |
| Destructor that does not throw | `remove()`, `clear()`, destructor |

`T` does not need `operator==`, a default constructor or assignment.

### Differences from `SBTree`

| Aspect | `SBTree` | `SBTreeT<T>` |
| :--- | :--- | :--- |
| Value type | `int` | Any `T` that meets the requirements above |
| Packaging | Compiled into `DSALib` | Header-only |
| Removing a node with two children | Copies the successor's value, then deletes the successor | Relinks the successor node, so `T` is not copied or assigned |
| Print helpers | Private and unused | Not included |
| Destructor | Virtual | Not virtual, so do not delete a derived object through an `SBTreeT` pointer |

---

## 2. Class Diagram

```mermaid
classDiagram
    direction LR

    class SBTreeT~T~ {
        -psBTreeNodeT~T~ m_pRoot
        +SBTreeT()
        +~SBTreeT()
        +insert(const T& val) void
        +search(const T& val) bool
        +remove(const T& val) void
        +height() int
        +isEmpty() bool
        +clear() void
        -insertRec(pNode, val) psBTreeNodeT~T~
        -searchRec(pNode, val) bool
        -removeRec(pNode, val) psBTreeNodeT~T~
        -detachMin(pNode, pMin) psBTreeNodeT~T~
        -destroyRec(pNode) void
        -nodeHeight(pNode) int
        -updateHeight(pNode) void
        -balanceFactor(pNode) int
        -rotateLeft(pNode) psBTreeNodeT~T~
        -rotateRight(pNode) psBTreeNodeT~T~
        -rebalance(pNode) psBTreeNodeT~T~
    }

    class tagBTreeNodeT~T~ {
        +T m_val
        +tagBTreeNodeT* m_pLeft
        +tagBTreeNodeT* m_pRight
        +int m_iHeight
    }

    SBTreeT "1" *-- "0..1" tagBTreeNodeT : m_pRoot
    tagBTreeNodeT "1" o-- "0..2" tagBTreeNodeT : left / right child
```

`sBTreeNodeT<T>` is an alias for `tagBTreeNodeT<T>`, and `psBTreeNodeT<T>` is an alias for `tagBTreeNodeT<T> *`.

---

## 3. Member Specifications

### 3.1 Data Members

| Member Name | Data Type | Description |
| :--- | :--- | :--- |
| `SBTreeT::m_pRoot` | `psBTreeNodeT<T>` | Root of the tree, or `nullptr` when the tree is empty. |
| `tagBTreeNodeT::m_val` | `T` | Value stored in the node. |
| `tagBTreeNodeT::m_pLeft` | `tagBTreeNodeT *` | Left child. All values in this subtree are smaller. |
| `tagBTreeNodeT::m_pRight` | `tagBTreeNodeT *` | Right child. All values in this subtree are larger. |
| `tagBTreeNodeT::m_iHeight` | `int` | Cached subtree height, counted in nodes (leaf = 1). |

### 3.2 Private Helpers

| Helper | Purpose | Time |
| :--- | :--- | :--- |
| `insertRec` / `removeRec` | Modify a subtree, rebalance it, and return its new root. | $O(\log n)$ |
| `searchRec` | Look for a value in a subtree. | $O(\log n)$ |
| `detachMin` | Unlink the smallest node without deleting it, and return the rebalanced remainder. | $O(\log n)$ |
| `destroyRec` | Delete every node in a subtree, children first. | $O(n)$ |
| `nodeHeight` | Return the cached height, or 0 for `nullptr`. | $O(1)$ |
| `updateHeight` | Recompute the cached height from the two children. | $O(1)$ |
| `balanceFactor` | Return left height minus right height. | $O(1)$ |
| `rotateLeft` / `rotateRight` | Rotate a subtree and return its new root. | $O(1)$ |
| `rebalance` | Update the height, then rotate if the node is out of balance. | $O(1)$ |

---

## 4. Public API Design & Operation Logic

#### `void insert(const T& val)`
* **Description:** Adds a copy of `val` to the tree. Duplicates are ignored.
* **Control Flow:**
  1. Descend left if `val < node`, or right if `node < val`.
  2. If neither is true, the value is already present, so return without changes.
  3. At an empty position, allocate a new leaf of height 1.
  4. Call `rebalance()` on each ancestor while the recursion unwinds.

#### `void remove(const T& val)`
* **Description:** Removes `val` from the tree. Does nothing if `val` is absent.
* **Control Flow:**
  1. Descend to the node equivalent to `val`.
  2. **Zero or one child:** Delete the node and put its child (or `nullptr`) in its place.
  3. **Two children:** Call `detachMin()` on the right subtree to unlink the in-order successor, link the successor in the node's place, and delete the node.
  4. Call `rebalance()` on the replacement node (two-children case) and on each ancestor while the recursion unwinds.

#### `bool search(const T& val) const`
* **Description:** Returns `true` if the tree holds a value equivalent to `val`.

#### `int height() const`
* **Description:** Returns the height counted in nodes: 0 for an empty tree, 1 for a single node.

#### `bool isEmpty() const`
* **Description:** Returns `true` if the tree has no nodes.

#### `void clear()`
* **Description:** Deletes all nodes. The tree can be used again afterwards. The destructor also calls `clear()`.

The balancing rules and the insert sequence are the same as in `SBTree`. See sections 5 and 6.1 of the [`SBTree` design document](SBTree_SDD.md).

---

## 5. Sequence Diagram: Removing a Node with Two Children

```mermaid
sequenceDiagram
    actor Client
    participant API as SBTreeT (public API)
    participant Rec as removeRec
    participant Min as detachMin
    participant Bal as rebalance

    Client->>API: remove(val)
    API->>Rec: removeRec(m_pRoot, val)
    Note over Rec: Recurse left or right until val is found

    Rec->>Min: detachMin(right subtree)
    Note over Min: Unlink the leftmost node
    loop Each node above the unlinked node, bottom up
        Min->>Bal: rebalance(node)
        Bal-->>Min: root of balanced subtree
    end
    Min-->>Rec: remaining right subtree, successor node

    Note over Rec: Link successor to both subtrees, then delete the old node

    loop Successor, then each ancestor, bottom up
        Rec->>Bal: rebalance(node)
        Bal-->>Rec: root of balanced subtree
    end

    Rec-->>API: new root
    Note over API: m_pRoot = new root
    API-->>Client: return
```

---

## 6. Complexity Analysis

Time assumes that comparing, copying and destroying a `T` are $O(1)$. Space is the additional space used by the call, including the recursion stack.

| Operation | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **insert** | $O(\log n)$ | $O(\log n)$ |
| **remove** | $O(\log n)$ | $O(\log n)$ |
| **search** | $O(\log n)$ | $O(\log n)$ |
| **height** | $O(1)$ | $O(1)$ |
| **isEmpty** | $O(1)$ | $O(1)$ |
| **clear** / destructor | $O(n)$ | $O(\log n)$ |

---

## 7. Known Constraints & Design Considerations

1. **No Access to Stored Values:**
   * There are no iterators, traversals or accessors. `search()` only reports whether a value is present.

2. **Move-Only Types:**
   * `insert()` copies its argument, so types such as `std::unique_ptr` cannot be inserted.

3. **Ordering Must Be Consistent:**
   * Values that break strict weak ordering, such as a floating-point NaN, make results unreliable.
   * `SBTreeT<const char*>` compares addresses, not text. Use `std::string` instead.

4. **Exception Safety:**
   * If allocation, the copy constructor or `operator<` throws, the exception propagates and the tree is left unchanged.

5. **Thread Safety:**
   * There is no internal locking. Callers must synchronise access if any thread modifies the tree.

---

## 8. Tests

`sBTreeTester` runs the `SBTreeT` tests after the `SBTree` tests. They cover the empty tree, insertion, removal, all four rotation cases, clearing, node cleanup, `std::string` values and a custom type with only `operator<`. One test also compares 2,000 pseudo-random operations with `std::set`.

---
