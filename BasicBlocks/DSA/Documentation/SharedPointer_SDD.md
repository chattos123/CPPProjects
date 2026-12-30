# `SimpleSharedPtr` Documentation

`SimpleSharedPtr<T>` is a custom, thread-safe RAII smart pointer implementation with shared ownership semantics using atomic reference counting and a type-erased control block.

---

## Architecture Overview

* **`SharedControlBlock`**: Base control block storing atomic `useCount` and `weakCount` counters along with a pure virtual `DestroyResource()` interface.
* **`TypedControlBlock<T>`**: Concrete control block holding the typed raw pointer `T*` to ensure proper destructor invocation when `useCount` drops to zero.
* **`SimpleSharedPtr<T>`**: Manages lifetime and shared ownership of `T*` through `SharedControlBlock*`, supporting copy/move semantics and friend access for `SimpleWeakPtr<U>`.

> **Note:** In the current implementation, the move constructor (`SimpleSharedPtr(SimpleSharedPtr&&)`) contains a `throw std::runtime_error(...)` inside a `noexcept` function, which will call `std::terminate()` if invoked.

---

## Significance of the Shared Control Block

The `SharedControlBlock` is the core architectural mechanism that makes shared ownership possible without duplicating or corrupting resource state:

1. **Centralized Lifetime State:** Storing `useCount` on the stack inside individual `SimpleSharedPtr` instances would mean copies never know when another copy is destroyed. Placing the counters in a single heap-allocated control block gives all owners a single source of truth.
2. **Thread-Safe Reference Counting:** By wrapping `useCount` and `weakCount` in `std::atomic<long>`, multiple threads can safely copy, assign, and destroy `SimpleSharedPtr` instances pointing to the same resource without data races.
3. **Type Erasure & Polymorphic Destruction:** Separating `SharedControlBlock` (type-agnostic) from `TypedControlBlock<T>` (type-aware) allows `SimpleSharedPtr<Base>` to safely delete a `Derived` object via `DestroyResource()`, even if `Base` lacks a virtual destructor.
4. **Decoupled Resource & Block Lifetimes (`weakCount`):** Tracking `weakCount` separately ensures the managed object (`T*`) can be destroyed immediately when `useCount` hits `0`, while keeping the control block alive until all `SimpleWeakPtr` observers also expire—preventing dangling pointer reads when checking `expired()`.

## Memory Layout (Stack vs. Heap)

When two `SimpleSharedPtr<T>` instances (`ptr1` and `ptr2`) share ownership of a resource, each pointer object lives on the **stack** (typically 16 bytes on a 64-bit system: two 8-byte pointers) while both the control block and the managed object reside separately on the **heap**.

```mermaid
flowchart LR
    subgraph Stack ["Stack Memory (Local Scope)"]
        direction TB
        subgraph Ptr1 ["ptr1 : SimpleSharedPtr&lt;T&gt;"]
            P1_Obj["m_ptr : T*"]
            P1_CB["m_controlBlock : SharedControlBlock*"]
        end

        subgraph Ptr2 ["ptr2 : SimpleSharedPtr&lt;T&gt;"]
            P2_Obj["m_ptr : T*"]
            P2_CB["m_controlBlock : SharedControlBlock*"]
        end
    end

    subgraph Heap ["Heap Memory (Dynamic Allocation)"]
        direction TB
        subgraph ControlBlock ["TypedControlBlock&lt;T&gt;"]
            VPTR["vptr -> TypedControlBlock vtable"]
            UseCnt["useCount : atomic&lt;long&gt; = 2"]
            WeakCnt["weakCount : atomic&lt;long&gt; = 0"]
            CB_Ptr["ptr : T*"]
        end

        subgraph Resource ["Managed Object (new T)"]
            ObjData["T instance data"]
        end
    end

    %% Direct data pointers
    P1_Obj --> Resource
    P2_Obj --> Resource

    %% Control block pointers
    P1_CB --> ControlBlock
    P2_CB --> ControlBlock

    %% Internal control block pointer to resource
    CB_Ptr -.->|"DestroyResource() deletes"| Resource
```

### Key Takeaways from the Layout
* **Zero-Overhead Dereferencing:** Because `m_ptr` points directly to `Managed Object (new T)` rather than going through `TypedControlBlock<T>`, calling `*ptr1` or `ptr1->member` requires only a single pointer dereference (same speed as a raw pointer).
* **Two Separate Heap Allocations:** Constructing via `SimpleSharedPtr<T>(new T())` performs two separate heap allocations—one for `T` and one for `TypedControlBlock<T>` (unlike `std::make_shared`, which fuses them into a single allocation).

---

## Class Diagram

```mermaid
---
config:
  theme: base
  themeVariables:
    background: "#f1f1f1"
    primaryColor: "#000000"
    primaryTextColor: "#ffffff"
    primaryBorderColor: "#000000"
    lineColor: "#000000"
    secondaryColor: "#111111"
    tertiaryColor: "#ffffff"
    classText: "#ffffff"
    textColor: "#000000"
    edgeLabelBackground: "#ffffff"
---
classDiagram
    namespace DSA.SmartPointers {
        class SharedControlBlock {
            <<abstract>>
            +std::atomic~long~ useCount
            +std::atomic~long~ weakCount
            +~SharedControlBlock()*
            +DestroyResource()* void
        }

        class TypedControlBlock~T~ {
            +T* ptr
            +TypedControlBlock(T* p)
            +DestroyResource() void
        }

        class SimpleSharedPtr~T~ {
            -T* m_ptr
            -SharedControlBlock* m_controlBlock
            -GetControlBlock() const noexcept SharedControlBlock*
            -Release() void
            +SimpleSharedPtr() constexpr noexcept
            +SimpleSharedPtr(T* ptr, SharedControlBlock* controlBlock) noexcept
            +SimpleSharedPtr(T* ptr) explicit
            +~SimpleSharedPtr()
            +SimpleSharedPtr(const SimpleSharedPtr& other) noexcept
            +operator=(const SimpleSharedPtr& other) noexcept SimpleSharedPtr&
            +SimpleSharedPtr(SimpleSharedPtr&& other) noexcept
            +operator=(SimpleSharedPtr&& other) noexcept SimpleSharedPtr&
            +operator*() const noexcept T&
            +operator->() const noexcept T*
            +Get() const noexcept T*
            +UseCount() const noexcept long
            +operator bool() const noexcept explicit
        }

        class SimpleWeakPtr~U~ {
            <<friend>>
        }
    }

    SharedControlBlock <|-- TypedControlBlock~T~ : inherits
    SimpleSharedPtr~T~ o-- SharedControlBlock : manages
    SimpleSharedPtr~T~ ..> TypedControlBlock~T~ : instantiates
    SimpleWeakPtr~U~ ..> SimpleSharedPtr~T~ : friend access
```

---

## Sequence Diagram

This diagram illustrates resource acquisition, reference count increments via copy construction, and staggered RAII destruction until `useCount` reaches `0`.

```mermaid
sequenceDiagram
    autonumber
    actor Caller
    participant Ptr1 as ptr1: SimpleSharedPtr<T>
    participant Ptr2 as ptr2: SimpleSharedPtr<T>
    participant CB as TypedControlBlock<T>
    participant Heap as Heap Memory (T*)

    Note over Caller, Heap: 1. Resource Acquisition
    Caller->>+Ptr1: SimpleSharedPtr(new T())
    Ptr1->>+CB: new TypedControlBlock<T>(ptr)
    CB-->>-Ptr1: useCount = 1, weakCount = 0
    Ptr1-->>-Caller: Log: Initial use_count: 1

    Note over Caller, Heap: 2. Shared Ownership (Copy Construction)
    Caller->>+Ptr2: SimpleSharedPtr(ptr1)
    Ptr2->>CB: ++m_controlBlock->useCount (now 2)
    Ptr2-->>-Caller: Log: use_count incremented to 2

    Note over Caller, Heap: 3. First Pointer Goes Out of Scope
    Caller->>+Ptr1: ~SimpleSharedPtr()
    Ptr1->>Ptr1: Release()
    Ptr1->>CB: --m_controlBlock->useCount (now 1)
    Note right of CB: useCount != 0, resource stays alive
    Ptr1->>Ptr1: m_ptr = nullptr
    deactivate Ptr1

    Note over Caller, Heap: 4. Last Pointer Goes Out of Scope
    Caller->>+Ptr2: ~SimpleSharedPtr()
    Ptr2->>Ptr2: Release()
    Ptr2->>+CB: --m_controlBlock->useCount (now 0)
    CB->>CB: DestroyResource()
    CB->>Heap: delete ptr
    CB-->>-Ptr2: Resource destroyed
    Ptr2->>CB: delete m_controlBlock
    Ptr2->>Ptr2: m_controlBlock = nullptr, m_ptr = nullptr
    deactivate Ptr2
```
