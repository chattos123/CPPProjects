/**
 * @file SBTreeT.h
 * @brief Declares the SBTreeT template class, a self-balancing (AVL) binary search tree.
 * @author Soumyajit C
 * @date 2026
 */

#pragma once

namespace DSA::Tree
{

/**
 * @struct tagBTreeNodeT
 * @brief Represents a node in the self-balancing binary search tree.
 *
 * @tparam T Type of value stored in the node.
 */
template <typename T>
struct tagBTreeNodeT
{
    T m_val;                 ///< Value stored in the node.
    tagBTreeNodeT *m_pLeft;  ///< Pointer to the left child node.
    tagBTreeNodeT *m_pRight; ///< Pointer to the right child node.
    int m_iHeight;           ///< Cached height of the subtree rooted here (leaf = 1).

    explicit tagBTreeNodeT(const T &val)
        : m_val(val), m_pLeft(nullptr), m_pRight(nullptr), m_iHeight(1) {}
};

/// Type alias for tagBTreeNodeT<T>.
template <typename T>
using sBTreeNodeT = tagBTreeNodeT<T>;

/// Type alias for pointer to tagBTreeNodeT<T>.
template <typename T>
using psBTreeNodeT = tagBTreeNodeT<T> *;

/**
 * @class SBTreeT
 * @brief Self-balancing (AVL) binary search tree of unique values.
 *
 * Template counterpart of SBTree, with the same public operations.
 *
 * @tparam T Type of value stored. Requires a copy constructor and a const-callable
 *           operator< that defines a strict weak ordering.
 */
template <typename T>
class SBTreeT
{
private:
    psBTreeNodeT<T> m_pRoot = nullptr; ///< Root node, or nullptr when the tree is empty.

    // Recursive internal helpers
    psBTreeNodeT<T> insertRec(psBTreeNodeT<T> pNode, const T &val);
    bool searchRec(const sBTreeNodeT<T> *pNode, const T &val) const;
    psBTreeNodeT<T> removeRec(psBTreeNodeT<T> pNode, const T &val);
    psBTreeNodeT<T> detachMin(psBTreeNodeT<T> pNode, psBTreeNodeT<T> &pMin);
    void destroyRec(psBTreeNodeT<T> pNode);

    // AVL balancing helpers
    int nodeHeight(const sBTreeNodeT<T> *pNode) const;
    void updateHeight(psBTreeNodeT<T> pNode);
    int balanceFactor(const sBTreeNodeT<T> *pNode) const;
    psBTreeNodeT<T> rotateLeft(psBTreeNodeT<T> pNode);
    psBTreeNodeT<T> rotateRight(psBTreeNodeT<T> pNode);
    psBTreeNodeT<T> rebalance(psBTreeNodeT<T> pNode);

public:
    /**
     * @brief Constructs an empty tree.
     */
    SBTreeT() = default;

    /**
     * @brief Destroys the tree and frees all node memory.
     */
    ~SBTreeT();

    // Prevent shallow pointer copies
    SBTreeT(const SBTreeT &) = delete;
    SBTreeT &operator=(const SBTreeT &) = delete;

    /**
     * @brief Inserts a value into the tree. Duplicate values are ignored.
     * @param[in] val Value to insert.
     * @remark Complexity: O(log n)
     */
    void insert(const T &val);

    /**
     * @brief Checks whether a value exists in the tree.
     * @param[in] val Value to look for.
     * @return true if the value is present, false otherwise.
     * @remark Complexity: O(log n)
     */
    bool search(const T &val) const;

    /**
     * @brief Removes a value from the tree. Does nothing if the value is absent.
     * @param[in] val Value to remove.
     * @remark Complexity: O(log n)
     */
    void remove(const T &val);

    /**
     * @brief Gets the height of the tree, counted in nodes.
     * @return 0 for an empty tree, 1 for a single node.
     * @remark Complexity: O(1)
     */
    int height() const;

    /**
     * @brief Checks whether the tree holds no nodes.
     * @return true if the tree is empty, false otherwise.
     * @remark Complexity: O(1)
     */
    bool isEmpty() const;

    /**
     * @brief Deletes all nodes, leaving an empty, reusable tree.
     * @remark Complexity: O(n)
     */
    void clear();
};

} // namespace DSA::Tree

// Include template implementation definitions
#include "SBTreeT.hpp"
