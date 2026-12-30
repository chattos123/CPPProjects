# `SimpleWeakPtr` Documentation

`SimpleWeakPtr<T>` is a custom, non-owning smart pointer that observes a resource managed by `SimpleSharedPtr<T>` without incrementing `useCount` or extending the object's lifetime. It prevents circular reference memory leaks and provides thread-safe promotion via `lock()`.

---

## Architecture Overview

* **`SimpleWeakPtr<T>`**: Holds a cached `T*` pointer and a `SharedControlBlock*` pointer, incrementing `weakCount` upon construction or copy.
* **`lock()` (Atomic Promotion)**: Uses a lock-free `compare_exchange_weak` CAS (Compare-And-Swap) loop on `useCount` to safely promote the weak pointer into a `SimpleSharedPtr<T>` only if the resource is still alive (`useCount > 0`).
* **`expired()`**: Checks whether `m_controlBlock` is null or `useCount == 0` without dereferencing the potentially destroyed resource.

> **Important Bug Note (Double-Increment & Control Block Deletion):**
> 1. **Double-Increment in `lock()`:** Inside `lock()`, `compare_exchange_weak` increments `useCount` by `1`, and then calling `SimpleSharedPtr<T>(m_ptr, m_controlBlock)` increments `useCount` **a second time** in its constructor body.
> 2. **Premature Control Block Deletion in `SimpleSharedPtr::Release()`:** In `SimpleSharedPtr.hpp`, `Release()` currently runs `delete m_controlBlock` as soon as `useCount == 0` without checking `weakCount == 0`. If a `SimpleWeakPtr` outlives the last `SimpleSharedPtr`, `m_controlBlock` becomes a dangling pointer.

---

## Significance of `SimpleWeakPtr` & `weakCount`

`SimpleWeakPtr<T>` solves critical lifetime management challenges that strong reference counting alone cannot handle:

1. **Breaking Circular References:** When two objects hold `SimpleSharedPtr` references to each other (e.g., parent-child trees, observer patterns, or doubly linked graphs), `useCount` never drops to `0`, causing a memory leak. Replacing one link with `SimpleWeakPtr` breaks the cycle.
2. **Thread-Safe Promotion (`lock()`):** Checking `if (!weak.expired())` followed by creating a `SimpleSharedPtr` is a classic TOCTOU (Time-of-Check to Time-of-Use) race condition in multithreaded code. `lock()` uses an atomic `compare_exchange_weak` loop to guarantee that `useCount` is only incremented if it has not already hit `0`.
3. **Decoupled Control Block Lifetime:** By tracking `weakCount` separately from `useCount`, the heavy managed object (`T*`) can be destroyed immediately when all strong owners disappear, while the lightweight `SharedControlBlock` remains alive in memory until the final `SimpleWeakPtr` calls `ReleaseWeak()`.

---

## Memory Layout (Stack vs. Heap — Active vs. Expired State)

### 1. Active State (`useCount = 1`, `weakCount = 1`)
Both `sharedPtr` and `weakPtr` live on the **stack**. `sharedPtr` contributes to `useCount`, while `weakPtr` contributes only to `weakCount`.

```mermaid
flowchart LR
    subgraph Stack ["Stack Memory (Local Scope)"]
        direction TB
        subgraph SharedPtr ["sharedPtr : SimpleSharedPtr&lt;T&gt;"]
            SP_Obj["m_ptr : T*"]
            SP_CB["m_controlBlock : SharedControlBlock*"]
        end

        subgraph WeakPtr ["weakPtr : SimpleWeakPtr&lt;T&gt;"]
            WP_Obj["m_ptr : T*"]
            WP_CB["m_controlBlock : SharedControlBlock*"]
        end
    end

    subgraph Heap ["Heap Memory (Dynamic Allocation)"]
        direction TB
        subgraph ControlBlock ["TypedControlBlock&lt;T&gt;"]
            UseCnt["useCount : atomic&lt;long&gt; = 1"]
            WeakCnt["weakCount : atomic&lt;long&gt; = 1"]
            CB_Ptr["ptr : T*"]
        end

        subgraph Resource ["Managed Object (new T)"]
            ObjData["T instance data (Alive)"]
        end
    end

    SP_Obj --> Resource
    WP_Obj -.->|"Cached pointer (do not dereference directly)"| Resource

    SP_CB --> ControlBlock
    WP_CB --> ControlBlock

    CB_Ptr -.-> Resource
```

### 2. Expired State (`useCount = 0`, `weakCount = 1`)
Once `sharedPtr` is destroyed, `T` is deleted from the heap, `CB_Ptr` becomes `nullptr`, and `weakPtr.m_ptr` is now **dangling**—which is why `weakPtr` must never expose `operator*()` or `operator->()` and must always go through `lock()`.

```mermaid
flowchart LR
    subgraph Stack ["Stack Memory"]
        subgraph WeakPtr ["weakPtr : SimpleWeakPtr&lt;T&gt;"]
            WP_Obj["m_ptr : T* (Dangling)"]
            WP_CB["m_controlBlock : SharedControlBlock*"]
        end
    end

    subgraph Heap ["Heap Memory"]
        subgraph ControlBlock ["TypedControlBlock&lt;T&gt; (Still Alive)"]
            UseCnt["useCount : atomic&lt;long&gt; = 0"]
            WeakCnt["weakCount : atomic&lt;long&gt; = 1"]
            CB_Ptr["ptr : nullptr"]
        end

        subgraph Freed ["Freed Memory"]
            ObjData["~T() Destroyed"]
        end
    end

    WP_Obj -.-x|"Dangling (Never dereferenced)"| Freed
    WP_CB --> ControlBlock
```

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

        class SimpleSharedPtr~T~ {
            -T* m_ptr
            -SharedControlBlock* m_controlBlock
            +SimpleSharedPtr(T* ptr, SharedControlBlock* controlBlock) noexcept
            +UseCount() const noexcept long
        }

        class SimpleWeakPtr~T~ {
            -T* m_ptr
            -SharedControlBlock* m_controlBlock
            -ReleaseWeak() void
            +SimpleWeakPtr() constexpr noexcept
            +SimpleWeakPtr(const SimpleSharedPtr~T~& sharedPtr) noexcept
            +~SimpleWeakPtr()
            +SimpleWeakPtr(const SimpleWeakPtr& other) noexcept
            +operator=(const SimpleWeakPtr& other) noexcept SimpleWeakPtr&
            +SimpleWeakPtr(SimpleWeakPtr&& other) noexcept
            +operator=(SimpleWeakPtr&& other) noexcept SimpleWeakPtr&
            +lock() const noexcept SimpleSharedPtr~T~
            +expired() const noexcept bool
        }
    }

    SimpleWeakPtr~T~ o-- SharedControlBlock : observes
    SimpleWeakPtr~T~ ..> SimpleSharedPtr~T~ : constructs / promotes via lock()
    SimpleSharedPtr~T~ o-- SharedControlBlock : owns
```

---

## Sequence Diagram

This diagram shows a `SimpleWeakPtr` observing a `SimpleSharedPtr`, successfully promoting via `lock()` while alive, and failing safely after the strong owner expires.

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
sequenceDiagram
    autonumber
    actor Caller
    participant SP as sp: SimpleSharedPtr<T>
    participant WP as wp: SimpleWeakPtr<T>
    participant Locked as lockedSp: SimpleSharedPtr<T>
    participant CB as TypedControlBlock<T>
    participant Heap as Heap Memory (T*)

    Note over Caller, Heap: 1. Weak Observer Creation
    Caller->>+WP: SimpleWeakPtr(sp)
    WP->>CB: ++m_controlBlock->weakCount (useCount=1, weakCount=1)
    WP-->>-Caller: Weak observer ready

    Note over Caller, Heap: 2. Successful Promotion via lock() (Resource Alive)
    Caller->>+WP: wp.lock()
    WP->>CB: currentCount = useCount.load() (1)
    WP->>CB: compare_exchange_weak(1 -> 2)
    WP->>+Locked: SimpleSharedPtr(m_ptr, m_controlBlock)
    Locked-->>-WP: Returns valid SimpleSharedPtr<T>
    WP-->>-Caller: lockedSp (valid)

    Caller->>+Locked: ~SimpleSharedPtr()
    Locked->>CB: --useCount (back to 1)
    deactivate Locked

    Note over Caller, Heap: 3. Strong Owner Destroyed (Resource Expires)
    Caller->>+SP: ~SimpleSharedPtr()
    SP->>CB: --useCount (hits 0)
    CB->>Heap: delete ptr (~T())
    Note right of CB: useCount=0, weakCount=1 (CB stays alive)
    deactivate SP

    Note over Caller, Heap: 4. Failed Promotion via lock() (Expired)
    Caller->>+WP: wp.lock()
    WP->>CB: currentCount = useCount.load() (0)
    Note right of WP: Loop condition (currentCount > 0) is false
    WP-->>-Caller: Returns empty SimpleSharedPtr<T>()

    Note over Caller, Heap: 5. Weak Observer Destroyed
    Caller->>+WP: ~SimpleWeakPtr()
    WP->>WP: ReleaseWeak()
    WP->>CB: --weakCount (hits 0) & useCount == 0
    WP->>CB: delete m_controlBlock
    deactivate WP
```
