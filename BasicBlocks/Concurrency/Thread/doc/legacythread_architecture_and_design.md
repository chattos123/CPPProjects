# `CLegacyThread` Cross-Platform Architecture & Design

This document details the architecture, task-polymorphism model, runtime execution sequence, and lifecycle state transitions of `CLegacyThread` within the `CPPLegacy` module, along with architectural trade-offs comparing C++98 concurrency primitives against modern `<future>` abstractions (`std::promise`, `std::packaged_task`, and `std::async`).

Designed for C++98/03 compatibility without `<thread>`, variadic templates, or lambdas, `CLegacyThread` wraps Win32 (`_beginthreadex`) and POSIX (`pthread_create`) behind a single platform-independent RAII interface.

---

## 1. Architectural Overview

In C++98/03, OS thread creation routines require a C-linkage or `static` entry function accepting a single `void*` context pointer:

* **Windows:** `unsigned __stdcall ThreadEntryPoint(void* context)` invoked via `_beginthreadex` (`<process.h>`), ensuring per-thread C runtime (CRT) state is initialized safely.
* **POSIX (Linux / macOS):** `void* ThreadEntryPoint(void* context)` invoked via `pthread_create` (`<pthread.h>`).

To allow callers to pass arbitrary function pointers, bound arguments, or functor objects without writing manual `void*` casts at every call site, `CLegacyThread` uses **type erasure via heap-allocated polymorphic task wrappers** (`ILegacyThreadTask`).

### Core Design Guarantees

1. **Non-Copyable Ownership:** Copy constructor and copy assignment are declared `private` (C++98 idiom), preventing two `CLegacyThread` instances from owning the same OS handle or double-joining.
2. **Strict Destructor Invariant:** Mirrors modern `std::thread::~thread()`—if a `CLegacyThread` is destroyed while still `Joinable()` (neither `Join()` nor `Detach()` was called), `std::abort()` is invoked to prevent silent resource leaks or detached background threads outliving stack state unexpectedly.
3. **Exception-Safe Task Teardown:** `ThreadEntryPoint` catches any unhandled exceptions escaping `task->Execute()` and guarantees `delete task` runs before the OS thread exits.

---

## 2. Class Diagram

The class hierarchy separates platform-independent callable erasure (`ILegacyThreadTask` and its templated adapters) from the OS-specific handle management inside `CLegacyThread`.

```mermaid
---
config:
  theme: base
  themeVariables:
    background: "#ffffff"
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
    class ILegacyThreadTask {
        <<interface>>
        +~ILegacyThreadTask()
        +Execute()* void
    }

    class CLegacyCallableTask~TCallable~ {
        -TCallable m_callable
        +CLegacyCallableTask(const TCallable& callable)
        +Execute() void
    }

    class CLegacyBoundTask~TFunc_TArg~ {
        -TFunc m_func
        -TArg m_arg
        +CLegacyBoundTask(TFunc func, const TArg& arg)
        +Execute() void
    }

    class CLegacyThread {
        -HANDLE m_handle
        -unsigned int m_threadId
        -pthread_t m_thread
        -bool m_joinable
        -bool m_started
        +CLegacyThread()
        +CLegacyThread(ILegacyThreadTask* rawTask)
        +CLegacyThread(const TCallable& callable)
        +CLegacyThread(TFunc func, const TArg& arg)
        +~CLegacyThread()
        +Joinable() bool
        +Join() void
        +Detach() void
        -StartTask(ILegacyThreadTask* task) void
        -ThreadEntryPoint(void* context) void*
    }

    ILegacyThreadTask <|-- CLegacyCallableTask~TCallable~ : implements
    ILegacyThreadTask <|-- CLegacyBoundTask~TFunc_TArg~ : implements
    CLegacyThread ..> ILegacyThreadTask : allocates & passes via void*

    style ILegacyThreadTask fill:#000000,stroke:#000000,color:#ffffff
    style CLegacyCallableTask fill:#000000,stroke:#000000,color:#ffffff
    style CLegacyBoundTask fill:#000000,stroke:#000000,color:#ffffff
    style CLegacyThread fill:#000000,stroke:#000000,color:#ffffff
```

### Component Responsibilities

* **`ILegacyThreadTask`:** Abstract base class providing a virtual destructor and pure virtual `Execute()` method so `ThreadEntryPoint` can invoke and destroy any concrete task polymorphically.
* **`CLegacyCallableTask<TCallable>`:** Stores a zero-argument functor or function pointer by value and invokes `m_callable()`.
* **`CLegacyBoundTask<TFunc, TArg>`:** Stores a unary function pointer (`TFunc`) and a copied payload (`TArg`) by value, invoking `m_func(m_arg)` on the worker thread.
* **`CLegacyThread`:** Owns the native OS thread handle (`HANDLE` on Win32, `pthread_t` on POSIX) and tracks joinability state.

---

## 3. Sequence Diagram

This sequence illustrates the handoff of heap-allocated task ownership from the caller thread to the OS worker thread, followed by synchronous teardown via `Join()`.

```mermaid
---
config:
  theme: base
  themeVariables:
    background: "#ffffff"
    primaryColor: "#000000"
    primaryTextColor: "#ffffff"
    primaryBorderColor: "#000000"
    lineColor: "#000000"
    secondaryColor: "#f3f4f6"
    tertiaryColor: "#ffffff"
    textColor: "#000000"
    actorBkg: "#000000"
    actorBorder: "#000000"
    actorTextColor: "#ffffff"
    actorLineColor: "#000000"
    signalColor: "#000000"
    signalTextColor: "#000000"
    noteBkgColor: "#f3f4f6"
    noteBorderColor: "#000000"
    noteTextColor: "#000000"
    labelBoxBkgColor: "#ffffff"
    labelBoxBorderColor: "#000000"
    labelTextColor: "#000000"
    loopTextColor: "#000000"
---
sequenceDiagram
    autonumber
    actor Caller as Caller Thread
    participant ThreadObj as CLegacyThread
    participant Task as CLegacyBoundTask
    participant OS as OS Thread API
    actor Worker as Worker Thread

    Caller->>ThreadObj: CLegacyThread(func, arg)
    ThreadObj->>Task: new CLegacyBoundTask(func, arg)
    Task-->>ThreadObj: ILegacyThreadTask* ptr

    ThreadObj->>OS: _beginthreadex / pthread_create(ThreadEntryPoint, task)
    alt OS Thread Creation Succeeded
        OS-->>Worker: schedule new OS thread
        OS-->>ThreadObj: valid handle / pthread_t
        ThreadObj->>ThreadObj: m_joinable = true, m_started = true
        ThreadObj-->>Caller: instance ready
    else OS Thread Creation Failed
        OS-->>ThreadObj: error code (0 / non-zero)
        ThreadObj->>Task: delete task
        ThreadObj-->>Caller: throw std::runtime_error
    end

    Worker->>ThreadObj: ThreadEntryPoint(void* context)
    ThreadObj->>Task: static_cast<ILegacyThreadTask*>(context)->Execute()
    Task->>Task: m_func(m_arg)
    Task-->>ThreadObj: execution finished
    ThreadObj->>Task: delete task
    Worker-->>OS: thread exits

    Caller->>ThreadObj: Join()
    ThreadObj->>OS: WaitForSingleObject + CloseHandle / pthread_join
    OS-->>ThreadObj: worker exit confirmed
    ThreadObj->>ThreadObj: m_joinable = false
    ThreadObj-->>Caller: return

    Caller->>ThreadObj: ~CLegacyThread()
    Note over ThreadObj: m_joinable is false so destructor exits safely
```

---

## 4. State Diagram

The `CLegacyThread` lifecycle tracks whether an OS thread is actively attached and joinable. Transitioning into `Joined` or `Detached` (`m_joinable == false`) is mandatory before destruction to avoid `std::abort()`.

```mermaid
stateDiagram-v2
    [*] --> DefaultConstructed : CLegacyThread()
    [*] --> Joinable : CLegacyThread(callable / func, arg)

    DefaultConstructed --> [*] : ~CLegacyThread() [m_joinable == false]

    Joinable --> Running : OS thread scheduled
    Running --> Joinable : Execute() finishes before Join or Detach

    Joinable --> Joined : Join() blocks until exit & closes handle
    Joinable --> Detached : Detach() releases handle ownership

    Joined --> [*] : ~CLegacyThread() [clean exit]
    Detached --> [*] : ~CLegacyThread() [clean exit]

    Joinable --> Aborted : ~CLegacyThread() called while still Joinable
    Aborted --> [*] : std::abort() terminates process
```

### State Transition Rules

* **`DefaultConstructed` (`m_joinable == false`):** Created via the default constructor with no underlying OS thread. Calling `Join()` or `Detach()` in this state throws `std::logic_error`.
* **`Joinable` (`m_joinable == true`):** Active thread handle owned by `CLegacyThread`. The thread may still be running or may have already finished `Execute()`, awaiting cleanup.
* **`Joined` / `Detached` (`m_joinable == false`):** Ownership has been cleanly resolved. Subsequent calls to `Join()` or `Detach()` throw `std::logic_error`, and the destructor completes safely.
* **`Aborted`:** Triggered if `~CLegacyThread()` runs while `m_joinable == true`, enforcing deterministic thread lifetime management.

---

## 5. Concurrency Abstractions & Performance Trade-Offs

When pairing threads (`CLegacyThread` or `std::thread`) with asynchronous result channels, choosing the right abstraction determines allocation overhead, execution control, and latency characteristics.

### Choosing the Right `<future>` Abstraction

| Abstraction | Control Over Execution | Heap & Thread Overhead | Best Architectural Use Case |
| :--- | :--- | :--- | :--- |
| **`std::promise<T>` / `CLegacyPromise<T>`** | **Manual** (producer explicitly calls `set_value()` or `set_exception()`) | 1 shared state allocation (`SharedState<T>`) | Callback-based APIs, event loops, multi-stage pipelines, or decoupling producer/consumer across custom threads |
| **`std::packaged_task<R(Args...)>`** | **Manual** (wraps a callable; worker executes `task(args...)` on any thread/pool) | 1 shared state allocation + callable storage | Custom worker thread pools and task queues where workers pop and execute queued jobs |
| **`std::async`** | **Automatic** (runtime manages thread spawn or deferred execution on `.get()`) | 1 shared state + potential OS thread creation overhead | Quick, isolated one-off background calculations without manual thread lifecycle management |

#### Key Architectural Insights
* **`std::promise` vs. `std::packaged_task`:** `std::promise` decouples *who computes the value* from *when the thread exits*, allowing a long-lived worker thread to fulfill promises at intermediate checkpoints. `std::packaged_task` binds fulfillment directly to callable completion and removes boilerplate `try/catch` forwarding in thread pools.
* **The `std::async` Destructor Blocking Trap:** A `std::future` returned by `std::promise` or `std::packaged_task` never blocks in its destructor—it simply decrements the shared state's reference count. By contrast, the last `std::future` referencing a shared state launched via `std::async(std::launch::async, ...)` **blocks in its destructor** until the background thread finishes. Discarding the return value (e.g., `std::async(std::launch::async, fn);`) forces synchronous execution.

### Low-Latency Pattern: Custom Allocators & Pre-Allocated Arenas

In latency-sensitive systems (such as real-time imaging pipelines or high-frequency IPC), default global `new`/`delete` heap allocations for the shared state can introduce allocator lock contention. Modern C++17 supports injecting a `std::pmr::polymorphic_allocator` via `std::allocator_arg` so the shared control block resides inside a pre-allocated buffer:

```cpp
#include <future>
#include <memory_resource> // C++17 PMR

// Pre-allocated buffer to avoid global heap fragmentation and lock contention
alignas(64) char buffer[1024];
std::pmr::monotonic_buffer_resource pool{buffer, sizeof(buffer)};
std::pmr::polymorphic_allocator<int> alloc{&pool};

// Shared state is constructed inside the pre-allocated arena instead of the heap
std::promise<int> prom(std::allocator_arg, alloc);
std::future<int> fut = prom.get_future();
```

#### Lifetime & Portability Considerations
1. **Arena Lifetime Invariant:** Because `std::promise` and `std::future` share ownership of the control block, `pool` and `buffer` **must outlive both objects** (ensure `worker.join()` completes before `buffer` goes out of scope).
2. **Standard Library Support:** Allocator-aware `std::promise` (`std::allocator_arg`) is supported in C++11–C++17 (deprecated in C++17 and removed in C++20/23).
3. **Legacy C++98 Equivalent (`CPPLegacy`):** In `CLegacySharedState<T>`, deterministic zero-heap allocation is achieved by overloading class-specific `operator new` and `operator delete` backed by a fixed-size memory pool, or by bypassing shared states entirely via lock-free SPSC ring buffers (`TestIPC::LockFreeRingBuffer`).