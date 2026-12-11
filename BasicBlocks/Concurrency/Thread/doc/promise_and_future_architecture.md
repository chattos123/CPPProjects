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
stateDiagram
    [*] --> FutureNotRetrieved : create promise

    FutureNotRetrieved --> FutureRetrieved : get_future

    FutureRetrieved --> DeferredReady : set_value_at_thread_exit
    FutureRetrieved --> DeferredReady : set_exception_at_thread_exit

    FutureNotRetrieved --> ReadyWithValue : set_value
    FutureRetrieved --> ReadyWithValue : set_value

    FutureNotRetrieved --> ReadyWithException : set_exception
    FutureRetrieved --> ReadyWithException : set_exception

    DeferredReady --> ReadyWithValue : thread exit value
    DeferredReady --> ReadyWithException : thread exit exception

    FutureNotRetrieved --> BrokenPromise : destroy promise
    FutureRetrieved --> BrokenPromise : destroy promise
    DeferredReady --> BrokenPromise : destroy promise

    BrokenPromise --> ReadyWithException : broken_promise

    ReadyWithValue --> Consumed : future.get
    ReadyWithException --> Consumed : future.get

    ReadyWithValue --> SharedRead : shared_future.get
    ReadyWithException --> SharedRead : shared_future.get

    SharedRead --> SharedRead : get again

    Consumed --> Released
    SharedRead --> Released

    Released --> [*]
```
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
    actorTextColor: "#ffff00"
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
stateDiagram-v2
    [*] --> FutureNotRetrieved

    note right of FutureNotRetrieved
        std::promise created
    end note

    FutureNotRetrieved --> FutureRetrieved
    FutureRetrieved --> DeferredReady

    FutureNotRetrieved --> ReadyWithValue
    FutureRetrieved --> ReadyWithValue

    FutureNotRetrieved --> ReadyWithException
    FutureRetrieved --> ReadyWithException

    DeferredReady --> ReadyWithValue
    DeferredReady --> ReadyWithException

    FutureNotRetrieved --> BrokenPromise
    FutureRetrieved --> BrokenPromise
    DeferredReady --> BrokenPromise

    BrokenPromise --> ReadyWithException

    ReadyWithValue --> Consumed
    ReadyWithException --> Consumed

    ReadyWithValue --> SharedRead
    ReadyWithException --> SharedRead

    SharedRead --> SharedRead

    Consumed --> Released
    SharedRead --> Released

    Released --> [*]
```
### State Diagram Explanation

The following state diagram models the lifecycle of the **shared state** associated with `std::promise`, `std::future`, and `std::shared_future`. The shared state acts as a synchronization mechanism between a **producer** (the promise) and one or more **consumers** (futures). It stores either a value, an exception, or a broken-promise error and remains alive until all references to it are released.

#### 1. Creation of the Shared State

The lifecycle begins when a `std::promise` is constructed.

```text
[*] → FutureNotRetrieved
```

At th*s point:

- A shared state is crea*ed.
- No future has been retrieved*yet.
- The state is pending and co*tains neither a value nor an excep*ion.

#### 2. Retrieving a Future
*A consumer obtains access to the s*ared state using:

```cpp
auto fut*re = promise.get_future();
```

Th*s causes the transition:

```text
*utureNotRetrieved → FutureRetrieve*
```

A `std::promise` can provide*only one `std::future`. Any attemp* to call `get_future()` more than *nce throws a `std::future_error`.
*#### 3. Making the State Ready wit* a Value

The producer can store a*value in the shared state:

```cpp*promise.set_value(result);
```

Th*s transitions the state to:

```te*t
FutureNotRetrieved/FutureRetriev*d → ReadyWithValue
```

Once the v*lue is stored:

- The shared state*becomes **ready**.
- Waiting consu*ers are notified.
- The value can *e retrieved through `future.get()`*

#### 4. Making the State Ready w*th an Exception

Instead of produc*ng a value, the producer may store*an exception:

```cpp
promise.set_*xception(std::current_exception())*
```

This causes the transition:
*```text
FutureNotRetrieved/FutureR*trieved → ReadyWithException
```

*hen a consumer later calls `future*get()`, the stored exception is au*omatically rethrown.

#### 5. Defe*red Readiness at Thread Exit

In s*me scenarios, the result should be*ome available only after the worke* thread has completed execution.

*his can be achieved using:

```cpp*promise.set_value_at_thread_exit(v*lue);
```

or

```cpp
promise.set_*xception_at_thread_exit(exceptionP*r);
```

Resulting transition:

``*text
FutureRetrieved → DeferredRea*y
```

The shared state does not b*come ready immediately. Instead:

*``text
DeferredReady → ReadyWithVa*ue
```

or

```text
DeferredReady * ReadyWithException
```

occurs au*omatically when the worker thread *xits.

This guarantees that all th*ead-local objects have been destro*ed before consumers observe the re*ult.

#### 6. Broken Promise Scena*io

If the promise is destroyed be*ore storing either a value or an e*ception, the shared state enters t*e **BrokenPromise** state:

```tex*
FutureNotRetrieved/FutureRetrieve*/DeferredReady → BrokenPromise
```*
The C++ runtime then stores a `st*::future_error` containing:

```cp*
std::future_errc::broken_promise
*``

This is represented by:

```te*t
BrokenPromise → ReadyWithExcepti*n
```

As a result, consumers rece*ve an exception rather than waitin* indefinitely.

#### 7. Consuming *he Result Using `std::future`

For*a regular future:

```cpp
future.g*t();
```

the following transition* occur:

```text
ReadyWithValue → *onsumed
ReadyWithException → Consu*ed
```

Characteristics of `std::f*ture`:

- Result can be retrieved *nly once.
- Ownership of the share* state is consumed by `get()`.
- S*bsequent calls to `get()` are inva*id.

#### 8. Consuming the Result *sing `std::shared_future`

A `std:*shared_future` allows multiple con*umers to access the same result:

*``cpp
sharedFuture.get();
```

Tra*sitions:

```text
ReadyWithValue →*SharedRead
ReadyWithException → Sh*redRead
```

Unlike `std::future`:*
- Multiple calls to `get()` are p*rmitted.
- Multiple threads can sa*ely access the result.
- The store* value or exception remains availa*le.

The self-loop:

```text
Share*Read → SharedRead
```

represents *epeated calls to `shared_future::g*t()`.

#### 9. Cleanup and Destruc*ion

When all futures, shared futu*es, and promises referencing the s*ared state have been destroyed:

`*`text
Consumed → Released
SharedRe*d → Released
```

the shared state*s reference count reaches zero.

F*nally:

```text
Released → [*]
```*
and the runtime deallocates the s*ared state.

### Key Takeaways

- *very `std::promise` owns a **share* state**.
- The shared state start* in a **pending** condition.
- It *ecomes **ready** when a value or e*ception is stored.
- Destroying an*unfulfilled promise produces a **b*oken_promise** exception.
- `std::*uture` supports **single-consumer *ccess**.
- `std::shared_future` su*ports **multiple readers**.
- The *hared state remains alive until al* associated handles are destroyed.*- Deferred completion*APIs (`set_value_at_thread_exit*)` and `set_exception_at_thread_ex*t()`) delay readiness until the wo*ker thread terminates.

This state*machine closely reflects the lifec*cle defined by the C++ Standard Li*rary's Promise/Future synchronizat*on*framework.