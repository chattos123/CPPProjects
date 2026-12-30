/**
 * @file SimpleUniquePtr.hpp
 * @brief Implements the SimpleUniquePtr template class methods. Included by SimpleUniquePtr.h.
 * @author Soumyajit C
 * @date 2026
 */

#ifndef SIMPLE_UNIQUE_PTR_HPP
#define SIMPLE_UNIQUE_PTR_HPP

#include "SimpleUniquePtr.h"

#include <iostream>

namespace DSA::SmartPointers 
{

    /**
     * @brief Deletes the managed object, if any, and clears the pointer.
     */
    template <typename T>
    void SimpleUniquePtr<T>::Cleanup() 
    {
        if (m_ptr != nullptr) 
        {
            std::cout << "  [SimpleUniquePtr] RAII cleanup: deleting address " << m_ptr << "\n";
            delete m_ptr;
            m_ptr = nullptr;
        }
    }

    /**
     * @brief Stores the raw pointer and takes ownership of it.
     */
    template <typename T>
    SimpleUniquePtr<T>::SimpleUniquePtr(T* ptr) : m_ptr(ptr) 
    {
        std::cout << "  [SimpleUniquePtr] Resource acquired at address: " << m_ptr << "\n";
    }

    /**
     * @brief Deletes the managed object through Cleanup().
     */
    template <typename T>
    SimpleUniquePtr<T>::~SimpleUniquePtr() 
    {
        Cleanup();
    }

    /**
     * @brief Takes the pointer from other and leaves it empty.
     */
    template <typename T>
    SimpleUniquePtr<T>::SimpleUniquePtr(SimpleUniquePtr&& other) noexcept : m_ptr(other.m_ptr) 
    {
        other.m_ptr = nullptr;
        std::cout << "  [SimpleUniquePtr] Ownership moved to new instance.\n";
    }

    /**
     * @brief Deletes the current object, then takes the pointer from other. Self-assignment does nothing.
     */
    template <typename T>
    SimpleUniquePtr<T>& SimpleUniquePtr<T>::operator=(SimpleUniquePtr&& other) noexcept 
    {
        if (this != &other) 
        {
            Cleanup();
            m_ptr = other.m_ptr;
            other.m_ptr = nullptr;
            std::cout << "  [SimpleUniquePtr] Ownership move-assigned.\n";
        }
        return *this;
    }

    /**
     * @brief Returns a reference to the managed object, without a null check.
     */
    template <typename T>
    T& SimpleUniquePtr<T>::operator*() const { return *m_ptr; }

    /**
     * @brief Returns the raw pointer for member access, without a null check.
     */
    template <typename T>
    T* SimpleUniquePtr<T>::operator->() const { return m_ptr; }

    /**
     * @brief Returns the raw pointer without changing ownership.
     */
    template <typename T>
    T* SimpleUniquePtr<T>::Get() const { return m_ptr; }

    /**
     * @brief Clears the pointer and returns its old value without deleting the object.
     */
    template <typename T>
    T* SimpleUniquePtr<T>::Release() 
    {
        T* temp = m_ptr;
        m_ptr = nullptr;
        return temp;
    }

} // namespace DSA::SmartPointers

#endif // SIMPLE_UNIQUE_PTR_HPP
