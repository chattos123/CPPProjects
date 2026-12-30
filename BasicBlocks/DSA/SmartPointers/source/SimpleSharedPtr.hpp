/**
 * @file SimpleSharedPtr.hpp
 * @brief Implements the TypedControlBlock and SimpleSharedPtr template methods. Included by SimpleSharedPtr.h.
 * @author Soumyajit C
 * @date 2026
 */

#ifndef SIMPLE_SHARED_PTR_HPP
#define SIMPLE_SHARED_PTR_HPP

#include "SimpleSharedPtr.h"

#include <iostream>
#include <stdexcept>

namespace DSA::SmartPointers 
{

    /**
     * @brief Stores the object pointer. The base class starts the strong count at 1.
     */
    template <typename T>
    TypedControlBlock<T>::TypedControlBlock(T* p) : ptr(p) {}

    /**
     * @brief Deletes the managed object once and clears the stored pointer.
     */
    template <typename T>
    void TypedControlBlock<T>::DestroyResource() 
    {
        if (ptr != nullptr) 
        {
            std::cout << "  [SimpleSharedPtr ControlBlock] Reference count hit 0. Deleting address " << ptr << "\n";
            delete ptr;
            ptr = nullptr;
        }
    }

    /**
     * @brief Returns the control block, or nullptr if this pointer is empty.
     */
    template <typename T>
    SharedControlBlock* SimpleSharedPtr<T>::GetControlBlock() const noexcept 
    {
        return m_controlBlock;
    }

    /**
     * @brief Decrements the strong count, and destroys the object and control block when it reaches 0.
     */
    template <typename T>
    void SimpleSharedPtr<T>::Release() 
    {
        if (m_controlBlock != nullptr) 
        {
            // Decrement atomic reference count safely across threads
            if (--m_controlBlock->useCount == 0) 
            {
                m_controlBlock->DestroyResource();
                delete m_controlBlock; // Free the control block itself
                m_controlBlock = nullptr;
            }
        }
        m_ptr = nullptr;
    }

    /**
     * @brief Constructs an empty pointer.
     */
    template <typename T>
    constexpr SimpleSharedPtr<T>::SimpleSharedPtr() noexcept : m_ptr(nullptr), m_controlBlock(nullptr) {}

    /**
     * @brief Joins an existing control block and increments its strong count.
     */
    template <typename T>
    SimpleSharedPtr<T>::SimpleSharedPtr(T* ptr, SharedControlBlock* controlBlock) noexcept : m_ptr(ptr), m_controlBlock(controlBlock) 
    {
        if (m_controlBlock != nullptr) 
        {
            ++m_controlBlock->useCount; // Atomically increment strong ref count
        }
    }

    /**
     * @brief Takes ownership of a raw pointer. No control block is allocated for nullptr.
     */
    template <typename T>
    SimpleSharedPtr<T>::SimpleSharedPtr(T* ptr) : m_ptr(ptr) 
    {
        if (ptr != nullptr) 
        {
            m_controlBlock = new TypedControlBlock<T>(ptr);
            std::cout << "  [SimpleSharedPtr] Resource acquired. Initial use_count: 1\n";
        } 
        else 
        {
            m_controlBlock = nullptr;
        }
    }

    /**
     * @brief Releases this share of ownership.
     */
    template <typename T>
    SimpleSharedPtr<T>::~SimpleSharedPtr() 
    {
        Release();
    }

    /**
     * @brief Copies both pointers and increments the strong count.
     */
    template <typename T>
    SimpleSharedPtr<T>::SimpleSharedPtr(const SimpleSharedPtr& other) noexcept : m_ptr(other.m_ptr), m_controlBlock(other.m_controlBlock) 
    {

        if (m_controlBlock != nullptr) 
        {
            ++m_controlBlock->useCount;
            std::cout << "  [SimpleSharedPtr] Copied. use_count incremented to: " << m_controlBlock->useCount.load() << "\n";
        }
    }

    /**
     * @brief Releases the current object, then shares ownership with other. Self-assignment does nothing.
     */
    template <typename T>
    SimpleSharedPtr<T>& SimpleSharedPtr<T>::operator=(const SimpleSharedPtr& other) noexcept 
    {
        if (this != &other) 
        {
            Release(); // Clean up current ownership
            m_ptr = other.m_ptr;
            m_controlBlock = other.m_controlBlock;

            if (m_controlBlock != nullptr) 
            {
                ++m_controlBlock->useCount;
                std::cout << "  [SimpleSharedPtr] Copy-assigned. use_count: " << m_controlBlock->useCount.load() << "\n";
            }
        }
        return *this;
    }

    /**
     * @brief Transfers both pointers from other and leaves it empty.
     */
    template <typename T>
    SimpleSharedPtr<T>::SimpleSharedPtr(SimpleSharedPtr&& other) noexcept : m_ptr(other.m_ptr), m_controlBlock(other.m_controlBlock) 
    {
        other.m_ptr = nullptr;
        other.m_controlBlock = nullptr;
        std::cout << "  [SimpleSharedPtr] Ownership moved.\n";
        throw std::runtime_error("Move constructor not implemented yet.");
    }

    /**
     * @brief Releases the current object, then takes ownership from other. Self-assignment does nothing.
     */
    template <typename T>
    SimpleSharedPtr<T>& SimpleSharedPtr<T>::operator=(SimpleSharedPtr&& other) noexcept 
    {
        if (this != &other) 
        {
            Release();
            m_ptr = other.m_ptr;
            m_controlBlock = other.m_controlBlock;
            other.m_ptr = nullptr;
            other.m_controlBlock = nullptr;
            std::cout << "  [SimpleSharedPtr] Ownership move-assigned.\n";
        }
        return *this;
    }

    /**
     * @brief Returns a reference to the managed object, without a null check.
     */
    template <typename T>
    T& SimpleSharedPtr<T>::operator*() const noexcept { return *m_ptr; }

    /**
     * @brief Returns the raw pointer for member access, without a null check.
     */
    template <typename T>
    T* SimpleSharedPtr<T>::operator->() const noexcept { return m_ptr; }

    /**
     * @brief Returns the raw pointer without changing ownership.
     */
    template <typename T>
    T* SimpleSharedPtr<T>::Get() const noexcept { return m_ptr; }

    /**
     * @brief Reads the current strong count, or returns 0 if this pointer is empty.
     */
    template <typename T>
    long SimpleSharedPtr<T>::UseCount() const noexcept 
    {
        //return (m_controlBlock != nullptr) ? m_controlBlock->useCount.load() : 0;
        if (m_controlBlock == nullptr) 
        {
            return 0; // Safe return if the shared pointer is empty/null
        }

        return m_controlBlock->useCount.load();
    }

    /**
     * @brief Returns true only if both the object and the control block are present.
     */
    template <typename T>
    SimpleSharedPtr<T>::operator bool() const noexcept 
    {
        bool bisValid = (m_ptr != nullptr && m_controlBlock != nullptr);
        return bisValid;
        //return (m_ptr != nullptr && m_controlBlock != nullptr);
    }

} // namespace DSA::SmartPointers

#endif // SIMPLE_SHARED_PTR_HPP
