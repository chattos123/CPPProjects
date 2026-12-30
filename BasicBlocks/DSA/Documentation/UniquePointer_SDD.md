# SimpleUniquePtr RAII implementation in Classic C++

### 1. Class Diagram

This diagram shows the SimpleUniquePtr<T> class structure, its private state, and its deleted copy operations alongside its enabled move semantics.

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
        class SimpleUniquePtr~T~ {
            -T* m_ptr
            -Cleanup() void
            +SimpleUniquePtr(T* ptr = nullptr)
            +~SimpleUniquePtr()
            +SimpleUniquePtr(const SimpleUniquePtr&) = delete
            +operator=(const SimpleUniquePtr&) SimpleUniquePtr& = delete
            +SimpleUniquePtr(SimpleUniquePtr&& other) noexcept
            +operator=(SimpleUniquePtr&& other) noexcept SimpleUniquePtr&
            +operator*() const T&
            +operator->() const T*
            +Get() const T*
            +Release() T*
        }
    }
```
### 2. Sequence Diagram

This diagram illustrates the full RAII lifecycle: resource acquisition, ownership transfer via move assignment (including cleanup of any existing resource), and automatic destruction when going out of scope.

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
    participant Ptr1 as ptr1: SimpleUniquePtr<T>
    participant Ptr2 as ptr2: SimpleUniquePtr<T>
    participant Heap as Heap Memory (T*)

    Note over Caller, Heap: 1. Resource Acquisition
    Caller->>+Ptr1: SimpleUniquePtr(new T())
    Ptr1->>Heap: Store address in m_ptr
    Ptr1-->>-Caller: Log: Resource acquired

    Note over Caller, Heap: 2. Ownership Transfer (Move Assignment)
    Caller->>+Ptr2: ptr2 = std::move(ptr1)
    alt this != &other
        Ptr2->>Ptr2: Cleanup() (deletes old m_ptr if not null)
        Ptr2->>Ptr1: Read other.m_ptr
        Ptr2->>Ptr2: Assign m_ptr = other.m_ptr
        Ptr2->>Ptr1: Set other.m_ptr = nullptr
        Ptr2-->>Caller: Log: Ownership move-assigned
    end
    deactivate Ptr2

    Note over Caller, Heap: 3. Out of Scope (RAII Destruction)
    Caller->>+Ptr1: ~SimpleUniquePtr()
    Ptr1->>Ptr1: Cleanup() (m_ptr is nullptr, does nothing)
    deactivate Ptr1

    Caller->>+Ptr2: ~SimpleUniquePtr()
    Ptr2->>+Ptr2: Cleanup()
    Ptr2->>Heap: delete m_ptr
    Ptr2->>Ptr2: m_ptr = nullptr
    Ptr2-->>-Ptr2: Log: RAII cleanup
    deactivate Ptr2
```
```
