/**
 * @file SimpleUniquePtr.h
 * @brief Declares the SimpleUniquePtr template class, a smart pointer with exclusive ownership.
 * @author Soumyajit C
 * @date 2026
 */

#ifndef SIMPLE_UNIQUE_PTR_H
#define SIMPLE_UNIQUE_PTR_H

namespace DSA::SmartPointers 
{

    /**
     * @class SimpleUniquePtr
     * @brief Smart pointer that is the only owner of an object and deletes it automatically.
     *
     * Ownership can be moved to another SimpleUniquePtr but not copied.
     *
     * @tparam T Type of the managed object. Arrays allocated with new[] are not supported.
     */
    template <typename T>
    class SimpleUniquePtr 
    {

    private:
        T* m_ptr; ///< Managed object, or nullptr when empty.

        /**
         * @brief Deletes the managed object, if any, and clears the pointer.
         */
        void Cleanup();

    public:
        /**
         * @brief Takes ownership of a raw pointer.
         * @param[in] ptr Object allocated with new, or nullptr to construct an empty pointer.
         *            It must not already be owned by another smart pointer.
         */
        explicit SimpleUniquePtr(T* ptr = nullptr);

        /**
         * @brief Deletes the managed object, if any.
         */
        ~SimpleUniquePtr();

        // Delete copy constructor and copy assignment to enforce unique ownership
        SimpleUniquePtr(const SimpleUniquePtr&) = delete;
        SimpleUniquePtr& operator=(const SimpleUniquePtr&) = delete;

        /**
         * @brief Takes ownership from another pointer.
         * @param[in,out] other Pointer to move from. It is left empty.
         */
        SimpleUniquePtr(SimpleUniquePtr&& other) noexcept;

        /**
         * @brief Deletes the current object, then takes ownership from another pointer.
         * @param[in,out] other Pointer to move from. It is left empty.
         * @return Reference to this pointer.
         * @warning Known issue, see fix_note.md: other must not be stored inside
         *          the object being deleted, as in head = std::move(head->next).
         */
        SimpleUniquePtr& operator=(SimpleUniquePtr&& other) noexcept;

        /**
         * @brief Dereferences the managed object.
         * @return Reference to the object. The behavior is undefined if this pointer is empty.
         */
        T& operator*() const;

        /**
         * @brief Accesses a member of the managed object.
         * @return Pointer to the object. It must not be null when used to access a member.
         */
        T* operator->() const;

        /**
         * @brief Gets the raw pointer without giving up ownership.
         * @return Pointer to the object, or nullptr if this pointer is empty.
         */
        T* Get() const;
        
        /**
         * @brief Gives up ownership without deleting the object.
         * @return Pointer to the object, or nullptr if this pointer was empty. The caller must delete it.
         */
        T* Release();
    };

} // namespace DSA::SmartPointers

// Include template implementation definitions
#include "SimpleUniquePtr.hpp"

#endif // SIMPLE_UNIQUE_PTR_H
