/**
 * @file SBTree.h
 * @brief Declares the SBTree class and node structures for a self-balancing binary search tree in the DSA library.
 * @author Soumyajit C
 * @date 2026
 */

#pragma once

#include "DSAExportMacro.h"

namespace DSA::Tree
{

/**
 * @struct tagBTreeNode
 * @brief Represents an individual node structure within the self-balancing binary search tree.
 */
struct tagBTreeNode
{
    int m_iVal;             ///< Integer value stored in the node.
    tagBTreeNode *m_pLeft;  ///< Pointer to the left child node.
    tagBTreeNode *m_pRight; ///< Pointer to the right child node.
    int m_iHeight;          ///< Cached height of the subtree rooted here (leaf = 1).
};

/// Type alias for tagBTreeNode structure.
using sNode = tagBTreeNode;

/// Type alias for pointer to a tagBTreeNode structure.
using psNode = tagBTreeNode *;

class DSA_API SBTree
{
private:
    // Data member to hold the root of the self-balancing binary search tree.
    psNode m_pRoot = nullptr; ///< Pointer to the root node of the self-balancing binary search tree.

    // Private helper functions for internal tree operations (e.g., rotations, balancing) can be declared here.
    // Recursive internal helpers
    psNode insertRec(psNode pNode, int val);
    bool searchRec(const psNode pNode, int val) const;
    psNode findMin(psNode pNode) const;
    psNode removeRec(psNode pNode, int val);
    int heightRec(const psNode pNode) const;

    void inorderRec(const psNode pNode) const;
    void preorderRec(const psNode pNode) const;
    void postorderRec(const psNode pNode) const;
    void destroyRec(psNode pNode);

    // AVL balancing helpers
    void updateHeight(psNode pNode);
    int balanceFactor(const psNode pNode) const;
    psNode rotateLeft(psNode pNode);
    psNode rotateRight(psNode pNode);
    psNode rebalance(psNode pNode);

public:
    /**
     * @brief Constructs an empty SBTree instance.
     *
     * Initializes root pointer to nullptr.
     *
     * @param None
     * @return None
     */
    SBTree() = default;

    /**
     * @brief Destructs the SBTree instance and frees allocated node memory.
     *
     * Recursively deallocates all remaining nodes to prevent memory leaks.
     *
     * @param None
     * @return None
     */
    virtual ~SBTree();

    // Prevent shallow pointer copies (Rule of 5)
    SBTree(const SBTree&) = delete;
    SBTree& operator=(const SBTree&) = delete;

    // Core BST operations
    void insert(int val);
    bool search(int val) const;
    void remove(int val);
    int height() const;
    bool isEmpty() const;
    void clear();
};  

} // namespace DSA::Tree
