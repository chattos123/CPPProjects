/**
 * @file SBTree.cpp
 * @brief Implementation of the SBTree self-balancing (AVL) binary search tree member functions.
 * @author Soumyajit C
 * @date 2026
 */

#include "SBTree.h"

#include <algorithm>
#include <iostream>

namespace DSA::Tree
{

/**
 * @brief Destructs the SBTree instance and frees all node memory.
 */
SBTree::~SBTree()
{
    clear();
}

/**
 * @brief Inserts a value into the tree. Duplicate values are ignored.
 * @param[in] val Value to insert.
 * @remark Complexity: O(log n)
 */
void SBTree::insert(int val)
{
    m_pRoot = insertRec(m_pRoot, val);
}

/**
 * @brief Checks whether a value exists in the tree.
 * @param[in] val Value to look for.
 * @return true if the value is present, false otherwise.
 * @remark Complexity: O(log n)
 */
bool SBTree::search(int val) const
{
    return searchRec(m_pRoot, val);
}

/**
 * @brief Removes a value from the tree. Does nothing if the value is absent.
 * @param[in] val Value to remove.
 * @remark Complexity: O(log n)
 */
void SBTree::remove(int val)
{
    m_pRoot = removeRec(m_pRoot, val);
}

/**
 * @brief Gets the height of the tree, counted in nodes.
 * @return 0 for an empty tree, 1 for a single node.
 * @remark Complexity: O(1)
 */
int SBTree::height() const
{
    return heightRec(m_pRoot);
}

/**
 * @brief Checks whether the tree holds no nodes.
 * @return true if the tree is empty, false otherwise.
 */
bool SBTree::isEmpty() const
{
    return m_pRoot == nullptr;
}

/**
 * @brief Deletes all nodes, leaving an empty, reusable tree.
 * @remark Complexity: O(n)
 */
void SBTree::clear()
{
    destroyRec(m_pRoot);
    m_pRoot = nullptr;
}

/**
 * @brief Inserts a value into the subtree and rebalances on the way up.
 * @return Root of the updated subtree.
 */
psNode SBTree::insertRec(psNode pNode, int val)
{
    if (pNode == nullptr)
    {
        return new sNode{val, nullptr, nullptr, 1};
    }

    if (val < pNode->m_iVal)
    {
        pNode->m_pLeft = insertRec(pNode->m_pLeft, val);
    }
    else if (val > pNode->m_iVal)
    {
        pNode->m_pRight = insertRec(pNode->m_pRight, val);
    }
    else
    {
        return pNode; // Duplicate: nothing changed
    }

    return rebalance(pNode);
}

/**
 * @brief Searches the subtree for a value.
 */
bool SBTree::searchRec(const psNode pNode, int val) const
{
    if (pNode == nullptr)
    {
        return false;
    }

    if (val == pNode->m_iVal)
    {
        return true;
    }

    return searchRec(val < pNode->m_iVal ? pNode->m_pLeft : pNode->m_pRight, val);
}

/**
 * @brief Finds the node with the smallest value in the subtree.
 * @return Pointer to the leftmost node, or nullptr if the subtree is empty.
 */
psNode SBTree::findMin(psNode pNode) const
{
    while (pNode != nullptr && pNode->m_pLeft != nullptr)
    {
        pNode = pNode->m_pLeft;
    }

    return pNode;
}

/**
 * @brief Removes a value from the subtree and rebalances on the way up.
 * @return Root of the updated subtree.
 */
psNode SBTree::removeRec(psNode pNode, int val)
{
    if (pNode == nullptr)
    {
        return nullptr;
    }

    if (val < pNode->m_iVal)
    {
        pNode->m_pLeft = removeRec(pNode->m_pLeft, val);
    }
    else if (val > pNode->m_iVal)
    {
        pNode->m_pRight = removeRec(pNode->m_pRight, val);
    }
    else if (pNode->m_pLeft == nullptr || pNode->m_pRight == nullptr)
    {
        // Zero or one child: the child (or nullptr) takes this node's place
        psNode pChild = (pNode->m_pLeft != nullptr) ? pNode->m_pLeft : pNode->m_pRight;
        delete pNode;
        return pChild;
    }
    else
    {
        // Two children: take the in-order successor's value, then remove the successor
        pNode->m_iVal = findMin(pNode->m_pRight)->m_iVal;
        pNode->m_pRight = removeRec(pNode->m_pRight, pNode->m_iVal);
    }

    return rebalance(pNode);
}

/**
 * @brief Gets the cached height of the subtree (0 if empty).
 */
int SBTree::heightRec(const psNode pNode) const
{
    return (pNode == nullptr) ? 0 : pNode->m_iHeight;
}

/**
 * @brief Prints the subtree in left-root-right (ascending) order.
 */
void SBTree::inorderRec(const psNode pNode) const
{
    if (pNode == nullptr)
    {
        return;
    }

    inorderRec(pNode->m_pLeft);
    std::cout << pNode->m_iVal << ' ';
    inorderRec(pNode->m_pRight);
}

/**
 * @brief Prints the subtree in root-left-right order.
 */
void SBTree::preorderRec(const psNode pNode) const
{
    if (pNode == nullptr)
    {
        return;
    }

    std::cout << pNode->m_iVal << ' ';
    preorderRec(pNode->m_pLeft);
    preorderRec(pNode->m_pRight);
}

/**
 * @brief Prints the subtree in left-right-root order.
 */
void SBTree::postorderRec(const psNode pNode) const
{
    if (pNode == nullptr)
    {
        return;
    }

    postorderRec(pNode->m_pLeft);
    postorderRec(pNode->m_pRight);
    std::cout << pNode->m_iVal << ' ';
}

/**
 * @brief Deletes every node in the subtree, children first.
 */
void SBTree::destroyRec(psNode pNode)
{
    if (pNode == nullptr)
    {
        return;
    }

    destroyRec(pNode->m_pLeft);
    destroyRec(pNode->m_pRight);
    delete pNode;
}

/**
 * @brief Recomputes a node's cached height from its children.
 */
void SBTree::updateHeight(psNode pNode)
{
    pNode->m_iHeight = 1 + (std::max)(heightRec(pNode->m_pLeft), heightRec(pNode->m_pRight));
}

/**
 * @brief Gets left height minus right height; positive means left-heavy.
 */
int SBTree::balanceFactor(const psNode pNode) const
{
    return heightRec(pNode->m_pLeft) - heightRec(pNode->m_pRight);
}

/**
 * @brief Rotates the subtree left. Requires a right child.
 * @return New root of the subtree.
 */
psNode SBTree::rotateLeft(psNode pNode)
{
    psNode pPivot = pNode->m_pRight;
    pNode->m_pRight = pPivot->m_pLeft;
    pPivot->m_pLeft = pNode;

    updateHeight(pNode); // Now the child, so it must be updated first
    updateHeight(pPivot);
    return pPivot;
}

/**
 * @brief Rotates the subtree right. Requires a left child.
 * @return New root of the subtree.
 */
psNode SBTree::rotateRight(psNode pNode)
{
    psNode pPivot = pNode->m_pLeft;
    pNode->m_pLeft = pPivot->m_pRight;
    pPivot->m_pRight = pNode;

    updateHeight(pNode); // Now the child, so it must be updated first
    updateHeight(pPivot);
    return pPivot;
}

/**
 * @brief Updates a node's height and restores the AVL property (balance within +/-1).
 * @return Root of the balanced subtree.
 */
psNode SBTree::rebalance(psNode pNode)
{
    updateHeight(pNode);
    const int iBalance = balanceFactor(pNode);

    if (iBalance > 1)
    {
        if (balanceFactor(pNode->m_pLeft) < 0) // Left-right case
        {
            pNode->m_pLeft = rotateLeft(pNode->m_pLeft);
        }
        return rotateRight(pNode);
    }

    if (iBalance < -1)
    {
        if (balanceFactor(pNode->m_pRight) > 0) // Right-left case
        {
            pNode->m_pRight = rotateRight(pNode->m_pRight);
        }
        return rotateLeft(pNode);
    }

    return pNode;
}

} // namespace DSA::Tree
