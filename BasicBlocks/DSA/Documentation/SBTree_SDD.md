# Detailed Design Document: `SBTree`

---

## 1. Class Overview & Architectural Goals

The `SBTree` class is a **self-balancing binary search tree** of unique integers, implemented as an **AVL tree**. After every insertion and removal it restores balance through rotations, so search, insert and remove stay $O(\log n)$ even for sorted input.

### Key Architectural Characteristics
* **Tree Type:** AVL tree. The heights of any node's two subtrees differ by at most 1.
* **Underlying Storage:** Heap-allocated `tagBTreeNode` nodes linked by raw pointers and owned by the tree.
* **Balance Tracking:** Each node caches its subtree height (`m_iHeight`), so a balance check is $O(1)$.
* **Duplicates:** Not stored. Inserting an existing value has no effect.
* **Copying:** Copy construction and copy assignment are deleted, which prevents two trees from owning the same nodes.

---

## 2. Class Diagram

```mermaid
classDiagram
    direction LR

    class SBTree {
        -psNode m_pRoot
        +SBTree()
        +~SBTree()
        +insert(int val) void
        +search(int val) bool
        +remove(int val) void
        +height() int
        +isEmpty() bool
        +clear() void
        -insertRec(psNode pNode, int val) psNode
        -searchRec(psNode pNode, int val) bool
        -findMin(psNode pNode) psNode
        -removeRec(psNode pNode, int val) psNode
        -heightRec(psNode pNode) int
        -inorderRec(psNode pNode) void
        -preorderRec(psNode pNode) void
        -postorderRec(psNode pNode) void
        -destroyRec(psNode pNode) void
        -updateHeight(psNode pNode) void
        -balanceFactor(psNode pNode) int
        -rotateLeft(psNode pNode) psNode
        -rotateRight(psNode pNode) psNode
        -rebalance(psNode pNode) psNode
    }

    class tagBTreeNode {
        +int m_iVal
        +tagBTreeNode* m_pLeft
        +tagBTreeNode* m_pRight
        +int m_iHeight
    }

    SBTree "1" *-- "0..1" tagBTreeNode : m_pRoot
    tagBTreeNode "1" o-- "0..2" tagBTreeNode : left / right child
```

`sNode` is an alias for `tagBTreeNode`, and `psNode` is an alias for `tagBTreeNode *`.

---

## 3. Member Specifications

### 3.1 `SBTree` Data Members

| Member Name | Data Type | Description |
| :--- | :--- | :--- |
| `m_pRoot` | `psNode` | Root of the tree, or `nullptr` when the tree is empty. |

### 3.2 `tagBTreeNode` Data Members

| Member Name | Data Type | Description |
| :--- | :--- | :--- |
| `m_iVal` | `int` | Value stored in the node. |
| `m_pLeft` | `tagBTreeNode *` | Left child. All values in this subtree are smaller. |
| `m_pRight` | `tagBTreeNode *` | Right child. All values in this subtree are larger. |
| `m_iHeight` | `int` | Cached subtree height, counted in nodes (leaf = 1). |

### 3.3 Private Helpers

| Helper | Purpose | Time |
| :--- | :--- | :--- |
| `insertRec` / `removeRec` | Modify a subtree, rebalance it, and return its new root. | $O(\log n)$ |
| `searchRec` | Look for a value in a subtree. | $O(\log n)$ |
| `findMin` | Find the leftmost node, used to locate the in-order successor. | $O(\log n)$ |
| `heightRec` | Return the cached height, or 0 for `nullptr`. It does not recurse. | $O(1)$ |
| `updateHeight` | Recompute the cached height from the two children. | $O(1)$ |
| `balanceFactor` | Return left height minus right height. | $O(1)$ |
| `rotateLeft` / `rotateRight` | Rotate a subtree and return its new root. | $O(1)$ |
| `rebalance` | Update the height, then rotate if the node is out of balance. | $O(1)$ |
| `inorderRec` / `preorderRec` / `postorderRec` | Print a subtree to `std::cout`. | $O(n)$ |
| `destroyRec` | Delete every node in a subtree, children first. | $O(n)$ |

---

## 4. Public API Design & Operation Logic

#### `void insert(int val)`
* **Description:** Adds `val` to the tree. Duplicates are ignored.
* **Control Flow:**
  1. Descend left or right by comparing `val` with each node.
  2. If `val` is found, return without changes.
  3. At an empty position, allocate a new leaf of height 1.
  4. Call `rebalance()` on each ancestor while the recursion unwinds.

#### `void remove(int val)`
* **Description:** Removes `val` from the tree. Does nothing if `val` is absent.
* **Control Flow:**
  1. Descend to the node holding `val`.
  2. **Zero or one child:** Delete the node and put its child (or `nullptr`) in its place.
  3. **Two children:** Copy in the value of the in-order successor (the smallest value in the right subtree), then remove the successor from the right subtree.
  4. Call `rebalance()` on each ancestor while the recursion unwinds.

#### `bool search(int val) const`
* **Description:** Returns `true` if `val` is in the tree.

#### `int height() const`
* **Description:** Returns the height counted in nodes: 0 for an empty tree, 1 for a single node.

#### `bool isEmpty() const`
* **Description:** Returns `true` if the tree has no nodes.

#### `void clear()`
* **Description:** Deletes all nodes. The tree can be used again afterwards. The destructor also calls `clear()`.

---

## 5. Balancing Rules

The balance factor is

$$\text{balance} = \text{height}(\text{left}) - \text{height}(\text{right})$$

`rebalance()` acts when it falls outside $[-1, 1]$:

| Case | Node Balance | Child Balance | Action |
| :--- | :--- | :--- | :--- |
| Left-left | $> 1$ | left child $\ge 0$ | `rotateRight(node)` |
| Left-right | $> 1$ | left child $< 0$ | `rotateLeft(left child)`, then `rotateRight(node)` |
| Right-right | $< -1$ | right child $\le 0$ | `rotateLeft(node)` |
| Right-left | $< -1$ | right child $> 0$ | `rotateRight(right child)`, then `rotateLeft(node)` |

---

## 6. Sequence Diagrams

### 6.1 Insert with Rebalancing

The tree already holds 10 (root) and 20 (its right child). Inserting 30 makes node 10 right-heavy, so a single left rotation makes 20 the new root. Calls to `updateHeight()` and `balanceFactor()` are summarised in notes.

```mermaid
sequenceDiagram
    actor Client
    participant API as SBTree (public API)
    participant Rec as insertRec
    participant Bal as rebalance
    participant Rot as rotateLeft

    Client->>API: insert(30)
    API->>Rec: insertRec(node 10, 30)
    Note over Rec: 30 > 10, go right
    Rec->>Rec: insertRec(node 20, 30)
    Note over Rec: 30 > 20, go right
    Rec->>Rec: insertRec(nullptr, 30)
    Note over Rec: Allocate node 30, height 1

    Rec->>Bal: rebalance(node 20)
    Note over Bal: height 2, balance -1
    Bal-->>Rec: node 20 (no rotation)

    Rec->>Bal: rebalance(node 10)
    Note over Bal: height 3, balance -2 (right-right case)
    Bal->>Rot: rotateLeft(node 10)
    Note over Rot: 20 becomes parent of 10 and 30
    Rot-->>Bal: node 20
    Bal-->>Rec: node 20

    Rec-->>API: node 20
    Note over API: m_pRoot = node 20
    API-->>Client: return
```

### 6.2 Remove

```mermaid
sequenceDiagram
    actor Client
    participant API as SBTree (public API)
    participant Rec as removeRec
    participant Min as findMin
    participant Bal as rebalance

    Client->>API: remove(val)
    API->>Rec: removeRec(m_pRoot, val)
    Note over Rec: Recurse left or right until val is found

    alt val not found
        Note over Rec: Reached nullptr, nothing to delete
    else Zero or one child
        Note over Rec: Delete node, child takes its place
    else Two children
        Rec->>Min: findMin(right subtree)
        Min-->>Rec: successor node
        Note over Rec: Copy successor value into node
        Rec->>Rec: removeRec(right subtree, successor value)
        Note over Rec: Successor node is deleted
    end

    loop Each visited node still in the tree, bottom up
        Rec->>Bal: rebalance(node)
        Bal-->>Rec: root of balanced subtree
    end

    Rec-->>API: new root
    Note over API: m_pRoot = new root
    API-->>Client: return
```

---

## 7. Complexity Analysis

Space is the additional space used by the call, including the recursion stack.

| Operation | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **insert** | $O(\log n)$ | $O(\log n)$ |
| **remove** | $O(\log n)$ | $O(\log n)$ |
| **search** | $O(\log n)$ | $O(\log n)$ |
| **height** | $O(1)$ | $O(1)$ |
| **isEmpty** | $O(1)$ | $O(1)$ |
| **clear** / destructor | $O(n)$ | $O(\log n)$ |

---

## 8. Known Constraints & Design Considerations

1. **Alias Conflict with `SList.h`:**
   * Both headers define global `sNode` and `psNode` aliases for different types, so they cannot be included in the same source file.

2. **Traversals Are Not Public:**
   * The in-order, pre-order and post-order helpers are private and no public method calls them yet.

3. **Error Handling:**
   * `insert()` lets `std::bad_alloc` propagate if allocation fails. The tree is left unchanged.
   * No other operation reports an error. Removing an absent value is silent.

4. **Thread Safety:**
   * There is no internal locking. Callers must synchronise access if any thread modifies the tree.

5. **DLL Export Requirements:**
   * The class is exported from `DSALib` through the `DSA_API` macro.

6. **Integer Values Only:**
   * To store other types, use the template version, [`SBTreeT<T>`](SBTreeT_SDD.md).

---
