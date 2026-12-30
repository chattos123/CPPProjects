/**
 * @file SimpleWeakPtr.hpp
 * @brief Implements the SimpleWeakPtr template class methods. Included by SimpleWeakPtr.h.
 * @author Soumyajit C
 * @date 2026
 */

#ifndef SIMPLE_WEAK_PTR_HPP
#define SIMPLE_WEAK_PTR_HPP

#include "SimpleWeakPtr.h"

namespace DSA::SmartPointers 
{

    /**
     * @brief Decrements the weak count, deletes the control block if both counts are 0, and clears this pointer.
     */
    template <typename T>
    void SimpleWeakPtr<T>::ReleaseWeak() 
    {
        if (m_controlBlock != nullptr) 
        {
            // Decrement weak reference count and delete control block if both counts hit 0
            if (--m_controlBlock->weakCount == 0 && m_controlBlock->useCount.load() == 0) 
            {
                delete m_controlBlock;
            }
        }
        m_ptr = nullptr;
        m_controlBlock = nullptr;
    }

    /**
     * @brief Constructs an empty pointer.
     */
    template <typename T>
    constexpr SimpleWeakPtr<T>::SimpleWeakPtr() noexcept : m_ptr(nullptr), m_controlBlock(nullptr) {}

    /**
     * @brief Copies both pointers from a shared pointer and increments the weak count.
     */
    template <typename T>
    SimpleWeakPtr<T>::SimpleWeakPtr(const SimpleSharedPtr<T>& sharedPtr) noexcept : m_ptr(sharedPtr.m_ptr), m_controlBlock(sharedPtr.m_controlBlock) 
    {
        if (m_controlBlock != nullptr) 
        {
            ++m_controlBlock->weakCount;
        }
    }

    /**
     * @brief Drops this weak reference.
     */
    template <typename T>
    SimpleWeakPtr<T>::~SimpleWeakPtr() 
    {
        ReleaseWeak();
    }

    /**
     * @brief Copies both pointers and increments the weak count.
     */
    template <typename T>
    SimpleWeakPtr<T>::SimpleWeakPtr(const SimpleWeakPtr& other) noexcept 
        : m_ptr(other.m_ptr), m_controlBlock(other.m_controlBlock) 
    {
        if (m_controlBlock != nullptr) 
        {
            ++m_controlBlock->weakCount;
        }
    }

    /**
     * @brief Drops the current weak reference, then copies other. Self-assignment does nothing.
     */
    template <typename T>
    SimpleWeakPtr<T>& SimpleWeakPtr<T>::operator=(const SimpleWeakPtr& other) noexcept 
    {
        if (this != &other) 
        {
            ReleaseWeak();
            m_ptr = other.m_ptr;
            m_controlBlock = other.m_controlBlock;

            if (m_controlBlock != nullptr) 
            {
                ++m_controlBlock->weakCount;
            }
        }

        return *this;
    }

    /**
     * @brief Transfers both pointers from other and leaves it empty.
     */
    template <typename T>
    SimpleWeakPtr<T>::SimpleWeakPtr(SimpleWeakPtr&& other) noexcept 
        : m_ptr(other.m_ptr), m_controlBlock(other.m_controlBlock) 
    {
        other.m_ptr = nullptr;
        other.m_controlBlock = nullptr;
    }

    /**
     * @brief Drops the current weak reference, then takes over from other. Self-assignment does nothing.
     */
    template <typename T>
    SimpleWeakPtr<T>& SimpleWeakPtr<T>::operator=(SimpleWeakPtr&& other) noexcept 
    {
        if (this != &other) 
        {
            ReleaseWeak();
            m_ptr = other.m_ptr;
            m_controlBlock = other.m_controlBlock;
            other.m_ptr = nullptr;
            other.m_controlBlock = nullptr;
        }
        return *this;
    }

    /**
     * @brief Returns a shared pointer to the object, or an empty one if it has been destroyed.
     *
     * The compare-and-swap loop increments the strong count only while it is above 0, so an object
     * that is already being destroyed cannot be revived.
     */
    template <typename T>
    SimpleSharedPtr<T> SimpleWeakPtr<T>::lock() const noexcept 
    {
        if (m_controlBlock == nullptr) 
        {
            return SimpleSharedPtr<T>();
        }

        long currentCount = m_controlBlock->useCount.load();

        while (currentCount > 0) 
        {
            if (m_controlBlock->useCount.compare_exchange_weak(currentCount, currentCount + 1)) 
            {
                return SimpleSharedPtr<T>(m_ptr, m_controlBlock);
            }
        }

        return SimpleSharedPtr<T>();
    }

    /**
     * @brief Returns true if this pointer is empty or the strong count is 0.
     */
    template <typename T>
    bool SimpleWeakPtr<T>::expired() const noexcept 
    {
        return m_controlBlock == nullptr || m_controlBlock->useCount.load() == 0;
    }

} // namespace DSA::SmartPointers

#endif // SIMPLE_WEAK_PTR_HPP
