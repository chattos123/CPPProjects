/**
 * @file SBTreeT.hpp
 * @brief Implements the SBTreeT template class methods. Included by SBTreeT.h.
 * @author Soumyajit C
 * @date 2026
 */

#pragma once

#include "SBTreeT.h"

#include <algorithm>

namespace DSA::Tree
{

template <typename T>
SBTreeT<T>::~SBTreeT()
{
    clear();
}

template <typename T>
void SBTreeT<T>::insert(const T &val)
{
    m_pRoot = insertRec(m_pRoot, val);
}

template <typename T>
bool SBTreeT<T>::search(const T &val) const
{
    return searchRec(m_pRoot, val);
}

template <typename T>
void SBTreeT<T>::remove(const T &val)
{
    m_pRoot = removeRec(m_pRoot, val);
}

template <typename T>
int SBTreeT<T>::height() const
{
    return nodeHeight(m_pRoot);
}

template <typename T>
bool SBTreeT<T>::isEmpty() const
{
    return m_pRoot == nullptr;
}

template <typename T>
void SBTreeT<T>::clear()
{
    destroyRec(m_pRoot);
    m_pRoot = nullptr;
}

/**
 * @brief Inserts a value into the subtree and rebalances on the way up.
 * @return Root of the updated subtree.
 */
template <typename T>
psBTreeNodeT<T> SBTreeT<T>::insertRec(psBTreeNodeT<T> pNode, const T &val)
{
    if (pNode == nullptr)
    {
        return new sBTreeNodeT<T>(val);
    }

    if (val < pNode->m_val)
    {
        pNode->m_pLeft = insertRec(pNode->m_pLeft, val);
    }
    else if (pNode->m_val < val)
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
template <typename T>
bool SBTreeT<T>::searchRec(const sBTreeNodeT<T> *pNode, const T &val) const
{
    if (pNode == nullptr)
    {
        return false;
    }

    if (val < pNode->m_val)
    {
        return searchRec(pNode->m_pLeft, val);
    }

    if (pNode->m_val < val)
    {
        return searchRec(pNode->m_pRight, val);
    }

    return true;
}

/**
 * @brief Removes a value from the subtree and rebalances on the way up.
 * @return Root of the updated subtree.
 */
template <typename T>
psBTreeNodeT<T> SBTreeT<T>::removeRec(psBTreeNodeT<T> pNode, const T &val)
{
    if (pNode == nullptr)
    {
        return nullptr;
    }

    if (val < pNode->m_val)
    {
        pNode->m_pLeft = removeRec(pNode->m_pLeft, val);
    }
    else if (pNode->m_val < val)
    {
        pNode->m_pRight = removeRec(pNode->m_pRight, val);
    }
    else if (pNode->m_pLeft == nullptr || pNode->m_pRight == nullptr)
    {
        // Zero or one child: the child (or nullptr) takes this node's place
        psBTreeNodeT<T> pChild = (pNode->m_pLeft != nullptr) ? pNode->m_pLeft : pNode->m_pRight;
        delete pNode;
        return pChild;
    }
    else
    {
        // Two children: relink the in-order successor here, so T is never copied or assigned
        psBTreeNodeT<T> pSuccessor = nullptr;
        psBTreeNodeT<T> pRight = detachMin(pNode->m_pRight, pSuccessor);
        pSuccessor->m_pLeft = pNode->m_pLeft;
        pSuccessor->m_pRight = pRight;
        delete pNode;
        pNode = pSuccessor;
    }

    return rebalance(pNode);
}

/**
 * @brief Unlinks the smallest node of a non-empty subtree without deleting it.
 * @param[in] pNode Root of the subtree. Must not be nullptr.
 * @param[out] pMin Receives the unlinked node.
 * @return Root of the remaining, balanced subtree.
 */
template <typename T>
psBTreeNodeT<T> SBTreeT<T>::detachMin(psBTreeNodeT<T> pNode, psBTreeNodeT<T> &pMin)
{
    if (pNode->m_pLeft == nullptr)
    {
        pMin = pNode;
        return pNode->m_pRight;
    }

    pNode->m_pLeft = detachMin(pNode->m_pLeft, pMin);
    return rebalance(pNode);
}

/**
 * @brief Deletes every node in the subtree, children first.
 */
template <typename T>
void SBTreeT<T>::destroyRec(psBTreeNodeT<T> pNode)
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
 * @brief Gets the cached height of the subtree (0 if empty).
 */
template <typename T>
int SBTreeT<T>::nodeHeight(const sBTreeNodeT<T> *pNode) const
{
    return (pNode == nullptr) ? 0 : pNode->m_iHeight;
}

/**
 * @brief Recomputes a node's cached height from its children.
 */
template <typename T>
void SBTreeT<T>::updateHeight(psBTreeNodeT<T> pNode)
{
    pNode->m_iHeight = 1 + (std::max)(nodeHeight(pNode->m_pLeft), nodeHeight(pNode->m_pRight));
}

/**
 * @brief Gets left height minus right height; positive means left-heavy.
 */
template <typename T>
int SBTreeT<T>::balanceFactor(const sBTreeNodeT<T> *pNode) const
{
    return nodeHeight(pNode->m_pLeft) - nodeHeight(pNode->m_pRight);
}

/**
 * @brief Rotates the subtree left. Requires a right child.
 * @return New root of the subtree.
 */
template <typename T>
psBTreeNodeT<T> SBTreeT<T>::rotateLeft(psBTreeNodeT<T> pNode)
{
    psBTreeNodeT<T> pPivot = pNode->m_pRight;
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
template <typename T>
psBTreeNodeT<T> SBTreeT<T>::rotateRight(psBTreeNodeT<T> pNode)
{
    psBTreeNodeT<T> pPivot = pNode->m_pLeft;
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
template <typename T>
psBTreeNodeT<T> SBTreeT<T>::rebalance(psBTreeNodeT<T> pNode)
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
