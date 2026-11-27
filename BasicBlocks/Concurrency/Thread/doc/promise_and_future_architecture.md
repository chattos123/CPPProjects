# C++ `std::promise` and `std::future` Architecture

This document illustrates the static structure, runtime synchronization sequence, and shared-state lifecycle of C++ `<future>` concurrency primitives.

## 1. Class Diagram

The `std::promise<T>` (producer) and `std::future<T>` / `std::shared_future<T>` (consumers) communicate through an implementation-defined, reference-counted shared state.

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
    class Promise~T~ {
        <<std::promise~T~>>
        -SharedState~T~* shared_state
        +promise()
        +promise(promise&&)
        +~promise()
        +get_future() Future~T~
        +set_value(T val) void
        +set_exception(exception_ptr p) void
        +set_value_at_thread_exit(T val) void
        +set_exception_at_thread_exit(exception_ptr p) void
    }

    class SharedState~T~ {
        <<implementation-defined>>
        -result_slot
        -bool ready
        -bool future_retrieved
        -std::mutex mtx
        -std::condition_variable cv
        -std::atomic~int~ ref_count
        +set_result(T) void
        +set_error(exception_ptr) void
        +wait() void
        +get() T
    }

    class Future~T~ {
        <<std::future~T~>>
        -SharedState~T~* shared_state
        +future()
        +future(future&&)
        +~future()
        +get() T
        +valid() bool
        +wait() void
        +wait_for(duration) future_status
        +wait_until(time_point) future_status
        +share() SharedFuture~T~
    }

    class SharedFuture~T~ {
        <<std::shared_future~T~>>
        -SharedState~T~* shared_state
        +shared_future()
        +shared_future(const shared_future&)
        +shared_future(future&&)
        +~shared_future()
        +get() const T&
        +valid() bool
        +wait() void
        +wait_for(duration) future_status
        +wait_until(time_point) future_status
    }

    Promise~T~ "1" --> "1" SharedState~T~ : writes value or exception
    Future~T~ "1" --> "1" SharedState~T~ : consumes once
    SharedFuture~T~ "0..*" --> "1" SharedState~T~ : reads concurrently
    Future~T~ ..> SharedFuture~T~ : share() transfers state

    style Promise fill:#000000,stroke:#000000,color:#ffffff
    style SharedState fill:#000000,stroke:#000000,color:#ffffff
    style Future fill:#000000,stroke:#000000,color:#ffffff
    style SharedFuture fill:#000000,stroke:#000000,color:#ffffff
```

## 2. Sequence Diagram

This flow shows a consumer thread creating a `std::promise`, retrieving its `std::future`, moving the promise to a worker thread, and blocking until the worker sets either a value or an exception.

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
    actor Consumer as Consumer Thread
    participant Promise as std::promise
    participant State as SharedState
    participant Future as std::future
    actor Worker as Worker Thread

    Consumer->>Promise: std::promise()
    Promise->>State: allocate (ref_count = 1)
    State-->>Promise: state ptr
    Promise-->>Consumer: promise instance

    Consumer->>Promise: get_future()
    Promise->>State: increment ref_count (2)
    Promise-->>Consumer: std::future

    Consumer->>Worker: spawn thread (std::move(promise))
    Note over Consumer,Worker: Promise ownership moves to Worker

    Consumer->>Future: get()
    Future->>State: wait()
    Note over State: Locks mutex while ready is false and Consumer waits on CV

    alt Normal Execution (Value Set)
        Worker->>Promise: set_value(result)
        Promise->>State: store result, ready = true
        Promise->>State: cv.notify_all()
        Promise-->>Worker: return
    else Exception Thrown in Worker
        Worker->>Promise: set_exception(ex_ptr)
        Promise->>State: store exception, ready = true
        Promise->>State: cv.notify_all()
        Promise-->>Worker: return
    end

    State-->>Future: wake up and return outcome
    Future->>State: decrement ref_count (1)
    Note over Future: Future becomes invalid (valid() == false)
    Future-->>Consumer: return T or rethrow exception

    Worker->>Promise: ~promise()
    Promise->>State: decrement ref_count (0)
    Note over State: SharedState deallocated when ref_count reaches 0
```
## 3. State Diagram

The shared state transitions from an unfulfilled pending state into either a ready state (via value or exception) or a broken-promise error state if the `std::promise` is destroyed before fulfilling it.

```mermaid
stateDiagram-v2
    [*] --> FutureNotRetrieved : std::promise created

    FutureNotRetrieved --> FutureRetrieved : promise.get_future()
    FutureRetrieved --> DeferredReady : set_value_at_thread_exit or set_exception_at_thread_exit

    FutureNotRetrieved --> ReadyWithValue : promise.set_value()
    FutureRetrieved --> ReadyWithValue : promise.set_value()
    DeferredReady --> ReadyWithValue : worker thread exits with value

    FutureNotRetrieved --> ReadyWithException : promise.set_exception()
    FutureRetrieved --> ReadyWithException : promise.set_exception()
    DeferredReady --> ReadyWithException : worker thread exits with exception

    FutureNotRetrieved --> BrokenPromise : promise destroyed before fulfillment
    FutureRetrieved --> BrokenPromise : promise destroyed before fulfillment
    DeferredReady --> BrokenPromise : promise destroyed before fulfillment
    BrokenPromise --> ReadyWithException : stores broken_promise future_error

    ReadyWithValue --> Consumed : future.get()
    ReadyWithException --> Consumed : future.get() rethrows

    ReadyWithValue --> SharedRead : shared_future.get()
    ReadyWithException --> SharedRead : shared_future.get() rethrows
    SharedRead --> SharedRead : subsequent shared_future.get()

    Consumed --> Released : all handles destroyed
    SharedRead --> Released : all handles destroyed
    Released --> [*] : SharedState deallocated
```
## 3. State Diagram

The shared state transitions from an unfulfilled pending state into either a ready state (via value or exception) or a broken-promise error state if the `std::promise` is destroyed before fulfilling it.

```mermaid
stateDiagram-v2
    [*] --> FutureNotRetrieved : std::promise created

   *FutureNotRetrieved --> FutureRetri*ved : promise.get_future()
    Fut*reRetrieved --> DeferredReady : se*_value_at_thread_exit
    FutureRe*rieved --> DeferredReady : set_exc*ption_at_thread_exit

    FutureNo*Retrieved --> ReadyWithValue : pro*ise.set_value()
    FutureRetrieve* --> ReadyWithValue : promise.set_*alue()
    DeferredReady --> Ready*ithValue : worker thread exits wit* value

    FutureNotRetrieved -->*ReadyWithException : promise.set_e*ception()
    FutureRetrieved --> *eadyWithException : promise.set_ex*eption()
    DeferredReady --> Rea*yWithException : worker thread exi*s with exception

    FutureNotRet*ieved --> BrokenPromise : promise *estroyed before fulfillment
    Fu*ureRetrieved --> BrokenPromise : p*omise destroyed before fulfillment*    DeferredReady --> BrokenPromis* : promise destroyed before fulfil*ment

    BrokenPromise --> ReadyW*thException : broken_promise store*

    ReadyWithValue --> Consumed : future.get()
    ReadyWithException --> Consumed : future.get()

    ReadyWithValue --> SharedRead : shared_future.get()
    ReadyWithException --> SharedRead : shared_future.get()

    SharedRead --> SharedRead : additional get()

    Consumed --> Released : all handles destroyed
    SharedRead --> Released : all handles destroyed

    Released --> [*] : SharedState deallocated
```