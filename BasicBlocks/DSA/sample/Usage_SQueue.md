# Using `SQueue`

A simple fixed-size FIFO queue of `int`.

## Setup

The class is compiled into `DSALib`, so link your target to it. On Windows, `DSALib.dll` must also be next to your executable:

```cmake
target_link_libraries(YourApp PRIVATE DSALib)
```

## Common Operations

| Operation | What it does |
| :--- | :--- |
| `enqueue(v)` | Add at the rear |
| `dequeue()` | Remove and return the front value |
| `front()` | Return the front value without removing it |
| `isEmpty()` / `isFull()` | Query the state |

## Example

```cpp
#include <iostream>
#include "SQueue.h"

using namespace DSA::Collection;

int main()
{
    SQueue queue;
    queue.enqueue(10);
    queue.enqueue(20);
    queue.enqueue(30);
    std::cout << "Front: " << queue.front() << "\n";

    while (!queue.isEmpty())
    {
        std::cout << queue.dequeue() << " ";
    }
    std::cout << "\n";
    return 0;
}
```

Output:

```text
Front: 10
10 20 30
```

## Notes

* **Slots are never reused.** Each queue object accepts 255 `enqueue()` calls in total, even if you dequeue in between. Use [SCircularQ](Usage_SCircularQ.md) for a long-lived queue.
* `enqueue()` on a full queue, and `dequeue()` or `front()` on an empty one, throw `std::runtime_error`.
