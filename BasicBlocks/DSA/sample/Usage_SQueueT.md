# Using `SQueueT`

A simple fixed-size FIFO queue of any type `T`, with 255 slots.

## Setup

The class is header-only. Linking to `DSALib` adds its include path:

```cmake
target_link_libraries(YourApp PRIVATE DSALib)
```

## Common Operations

| Operation | What it does |
| :--- | :--- |
| `enqueue(v)` | Add at the rear |
| `dequeue()` | Remove and return the front value |
| `front()` | Return a copy of the front value |
| `isEmpty()` / `isFull()` | Query the state |

## Example

```cpp
#include <iostream>
#include <string>
#include "SQueueT.h"

using namespace DSA::Collection;

int main()
{
    SQueueT<std::string> jobs;
    jobs.enqueue("compile");
    jobs.enqueue("test");
    jobs.enqueue("deploy");
    std::cout << "Next: " << jobs.front() << "\n";

    while (!jobs.isEmpty())
    {
        std::cout << "Running " << jobs.dequeue() << "\n";
    }
    return 0;
}
```

Output:

```text
Next: compile
Running compile
Running test
Running deploy
```

## Notes

* Freed slots are reused only once the queue becomes completely empty, so `isFull()` can be true with fewer than 255 elements. [SCircularQT](Usage_SCircularQT.md) reuses them straight away.
* `enqueue()` on a full queue, and `dequeue()` or `front()` on an empty one, throw `std::runtime_error`.
