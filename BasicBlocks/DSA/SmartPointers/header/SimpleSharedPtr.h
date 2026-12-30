/**
 * @file SimpleSharedPtr.h
 * @brief Declares the SimpleSharedPtr template class and the control blocks that hold its reference counts.
 * @author Soumyajit C
 * @date 2026
 */

#ifndef SIMPLE_SHARED_PTR_H
#define SIMPLE_SHARED_PTR_H

#include <atomic>

namespace DSA::SmartPointers 
{

    /**
     * @struct SharedControlBlock
     * @brief Reference counts shared by all smart pointers that refer to one object.
     *
     * Does not depend on the managed type, so SimpleSharedPtr and SimpleWeakPtr can use it
     * without knowing how the object is destroyed.
     */
    struct SharedControlBlock 
    {
        std::atomic<long> useCount{1}; ///< Number of SimpleSharedPtr owners.
        std::atomic<long> weakCount{0}; ///< Number of SimpleWeakPtr observers.

        /**
         * @brief Virtual destructor, so derived control blocks can be deleted through a base pointer.
         */
        virtual ~SharedControlBlock() = default;

        /**
         * @brief Destroys the managed object. Called when the strong count reaches 0.
         */
        virtual void DestroyResource() = 0; // Pure virtual cleanup handler
    };

    /**
     * @struct TypedControlBlock
     * @brief Control block that stores the typed pointer and deletes the managed object.
     *
     * @tparam T Type of the managed object.
     */
    template <typename T>
    struct TypedControlBlock : public SharedControlBlock 
    {
        T* ptr; ///< Managed object, or nullptr after it is destroyed.

        /**
         * @brief Constructs a control block for an object, with a strong count of 1.
         * @param[in] p Pointer to the object to manage.
         */
        explicit TypedControlBlock(T* p);

        /**
         * @brief Deletes the managed object and clears the stored pointer. Does nothing if it is already null.
         */
        void DestroyResource() override;
    };

    /**
     * @class SimpleSharedPtr
     * @brief Smart pointer that shares ownership of an object through reference counting.
     *
     * The object is deleted when the last SimpleSharedPtr that owns it is destroyed or reassigned.
     * The reference counts are atomic, so separate instances that share an object can be used from
     * different threads. Access to a single instance, or to the object itself, is not synchronized.
     *
     * @tparam T Type of the managed object.
     */
    template <typename T>
    class SimpleSharedPtr 
    {
    // ADDED: Allow SimpleWeakPtr to access private members
    template <typename U> friend class SimpleWeakPtr;

    /**
     * @brief Gets the control block used by this pointer.
     * @return Pointer to the control block, or nullptr if this pointer is empty.
     */
    SharedControlBlock* GetControlBlock() const noexcept;
    
    private:
        T* m_ptr; ///< Managed object, or nullptr when empty.
        SharedControlBlock* m_controlBlock; ///< Shared reference counts, or nullptr when empty.

        /**
         * @brief Gives up this pointer's share of ownership.
         *
         * Destroys the object and the control block if this was the last owner.
         * @warning Known issue, see fix_note.md: the control block is deleted
         *          even if SimpleWeakPtr instances still refer to it.
         */
        void Release();

    public:
        /**
         * @brief Constructs an empty pointer that owns nothing.
         */
        constexpr SimpleSharedPtr() noexcept;

        /**
         * @brief Constructs a pointer that joins an existing control block and increments its strong count.
         * @param[in] ptr Pointer to the managed object.
         * @param[in] controlBlock Control block that already manages ptr, or nullptr.
         */
        SimpleSharedPtr(T* ptr, SharedControlBlock* controlBlock) noexcept;

        /**
         * @brief Takes ownership of a raw pointer and allocates its control block.
         * @param[in] ptr Object allocated with new, or nullptr to construct an empty pointer.
         *            It must not already be owned by another smart pointer.
         * @throws std::bad_alloc if the control block cannot be allocated.
         * @warning Known issue, see fix_note.md: ptr leaks if that allocation fails.
         */
        explicit SimpleSharedPtr(T* ptr);

        /**
         * @brief Releases ownership, and destroys the object if this was the last owner.
         */
        ~SimpleSharedPtr();

        /**
         * @brief Shares ownership with another pointer and increments the strong count.
         * @param[in] other Pointer to share ownership with.
         */
        SimpleSharedPtr(const SimpleSharedPtr& other) noexcept;

        /**
         * @brief Releases the current object, then shares ownership with another pointer.
         * @param[in] other Pointer to share ownership with.
         * @return Reference to this pointer.
         * @warning Known issue, see fix_note.md: other must not be stored inside
         *          the object being released, as in head = head->next.
         */
        SimpleSharedPtr& operator=(const SimpleSharedPtr& other) noexcept;

        /**
         * @brief Transfers ownership from another pointer without changing the strong count.
         * @param[in,out] other Pointer to move from. It is left empty.
         * @warning Known issue, see fix_note.md: this constructor currently
         *          throws, which ends the program because it is noexcept.
         */
        SimpleSharedPtr(SimpleSharedPtr&& other) noexcept;

        /**
         * @brief Releases the current object, then takes ownership from another pointer.
         * @param[in,out] other Pointer to move from. It is left empty.
         * @return Reference to this pointer.
         * @warning Known issue, see fix_note.md: other must not be stored inside
         *          the object being released.
         */
        SimpleSharedPtr& operator=(SimpleSharedPtr&& other) noexcept;

        /**
         * @brief Dereferences the managed object.
         * @return Reference to the object. The behavior is undefined if this pointer is empty.
         */
        T& operator*() const noexcept;

        /**
         * @brief Accesses a member of the managed object.
         * @return Pointer to the object. It must not be null when used to access a member.
         */
        T* operator->() const noexcept;

        /**
         * @brief Gets the raw pointer without giving up ownership.
         * @return Pointer to the object, or nullptr if this pointer is empty.
         */
        T* Get() const noexcept;

        /**
         * @brief Gets the number of SimpleSharedPtr instances that own the object.
         * @return Strong count, or 0 if this pointer is empty. Other threads may change it at any time.
         */
        long UseCount() const noexcept;

        /**
         * @brief Checks whether this pointer owns an object.
         * @return true if it owns an object, false if it is empty.
         */
        explicit operator bool() const noexcept;
    };

} // namespace DSA::SmartPointers

// Include template implementation definitions
#include "SimpleSharedPtr.hpp"

#endif // SIMPLE_SHARED_PTR_H
