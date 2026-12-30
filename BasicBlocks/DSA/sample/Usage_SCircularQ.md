# Using `SCircularQ`

A fixed-capacity FIFO queue of `int`, holding up to 255 elements. It wraps around, so freed slots are reused.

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
#include <stdexcept>
#include "SCircularQ.h"

using namespace DSA::Collection;

int main()
{
    SCircularQ queue;
    for (int i = 1; i <= 255; ++i)
    {
        queue.enqueue(i);
    }

    try
    {
        queue.enqueue(256);
    }
    catch (const std::runtime_error& e)
    {
        std::cout << "Error: " << e.what() << "\n";
    }

    std::cout << "Removed: " << queue.dequeue() << "\n";
    queue.enqueue(256); // Reuses the freed slot
    std::cout << "Front: " << queue.front() << std::boolalpha
              << ", full: " << queue.isFull() << "\n";
    return 0;
}
```

Output:

```text
Error: Circular queue overflow
Removed: 1
Front: 2, full: true
```

## Notes

* `enqueue()` on a full queue, and `dequeue()` or `front()` on an empty one, throw `std::runtime_error`.
* See the [design document](../Documentation/SCircularQ_SDD.md) for how the wrap-around works.
