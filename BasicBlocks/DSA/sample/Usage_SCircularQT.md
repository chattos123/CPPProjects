# Using `SCircularQT`

A fixed-capacity FIFO queue of any type `T`, holding up to 255 elements. It wraps around, so freed slots are reused, and it can be iterated.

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
| `begin()` / `end()` | Iterate from front to rear |

## Example

```cpp
#include <iostream>
#include <iterator>
#include <string>
#include "SCircularQT.h"

using namespace DSA::Collection;

int main()
{
    SCircularQT<std::string> queue;
    queue.enqueue("Ana");
    queue.enqueue("Ben");
    queue.enqueue("Cy");

    std::cout << "Serving: " << queue.dequeue() << "\n";
    queue.enqueue("Dee");

    std::cout << "Waiting:";
    for (const auto& name : queue) // Does not remove elements
    {
        std::cout << " " << name;
    }
    std::cout << "\nNext: " << queue.front() << "\n";
    return 0;
}
```

Output:

```text
Serving: Ana
Waiting: Ben Cy Dee
Next: Ben
```

## Notes

* `enqueue()` on a full queue, and `dequeue()` or `front()` on an empty one, throw `std::runtime_error`.
* Include `<iterator>` before `SCircularQT.h`. The header uses it without including it.
* There is no const iterator, so a `const SCircularQT` cannot be used in a range-based `for`.
