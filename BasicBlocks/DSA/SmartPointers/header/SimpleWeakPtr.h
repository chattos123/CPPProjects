/**
 * @file SimpleWeakPtr.h
 * @brief Declares the SimpleWeakPtr template class, a non-owning observer of a SimpleSharedPtr object.
 * @author Soumyajit C
 * @date 2026
 */

#ifndef SIMPLE_WEAK_PTR_H
#define SIMPLE_WEAK_PTR_H

#include "SimpleSharedPtr.h"

namespace DSA::SmartPointers 
{

    /**
     * @class SimpleWeakPtr
     * @brief Smart pointer that observes an object owned by SimpleSharedPtr without keeping it alive.
     *
     * Call lock() to get a SimpleSharedPtr before using the object. Weak pointers can be used to
     * break ownership cycles between shared pointers.
     *
     * @tparam T Type of the observed object.
     * @warning Known issue, see fix_note.md: a SimpleWeakPtr must not outlive
     *          the last SimpleSharedPtr, because the control block is deleted with that owner.
     */
    template <typename T>
    class SimpleWeakPtr 
    {
    private:
        T* m_ptr; ///< Observed object, or nullptr when empty.
        SharedControlBlock* m_controlBlock; ///< Shared reference counts, or nullptr when empty.

        /**
         * @brief Stops observing the object and clears this pointer.
         *
         * Deletes the control block if no strong or weak references remain.
         */
        void ReleaseWeak();

    public:
        /**
         * @brief Constructs an empty pointer that observes nothing.
         */
        constexpr SimpleWeakPtr() noexcept;

        /**
         * @brief Observes the object owned by a shared pointer and increments the weak count.
         * @param[in] sharedPtr Shared pointer to observe. Its strong count does not change.
         */
        SimpleWeakPtr(const SimpleSharedPtr<T>& sharedPtr) noexcept;

        /**
         * @brief Stops observing the object. The object itself is not destroyed.
         */
        ~SimpleWeakPtr();

        /**
         * @brief Observes the same object as another weak pointer and increments the weak count.
         * @param[in] other Weak pointer to copy.
         */
        SimpleWeakPtr(const SimpleWeakPtr& other) noexcept;

        /**
         * @brief Stops observing the current object, then observes the same object as another weak pointer.
         * @param[in] other Weak pointer to copy.
         * @return Reference to this pointer.
         */
        SimpleWeakPtr& operator=(const SimpleWeakPtr& other) noexcept;

        /**
         * @brief Takes over the observation from another weak pointer without changing the weak count.
         * @param[in,out] other Weak pointer to move from. It is left empty.
         */
        SimpleWeakPtr(SimpleWeakPtr&& other) noexcept;

        /**
         * @brief Stops observing the current object, then takes over from another weak pointer.
         * @param[in,out] other Weak pointer to move from. It is left empty.
         * @return Reference to this pointer.
         */
        SimpleWeakPtr& operator=(SimpleWeakPtr&& other) noexcept;

        /**
         * @brief Tries to get shared ownership of the observed object.
         * @return Shared pointer to the object, or an empty one if the object has been destroyed.
         * @warning Known issue, see fix_note.md: each successful call counts the new
         *          owner twice, so the object is never deleted.
         */
        SimpleSharedPtr<T> lock() const noexcept;

        /**
         * @brief Checks whether the observed object is gone.
         * @return true if the object has been destroyed or this pointer is empty, false otherwise.
         * @remark With multiple threads, a false result can be out of date immediately. Use lock() instead.
         */
        bool expired() const noexcept;
    };

} // namespace DSA::SmartPointers

// Include template implementation definitions
#include "SimpleWeakPtr.hpp"

#endif // SIMPLE_WEAK_PTR_H
