# Using `SDecendingPriorityQT`

A priority queue of any type `T` that always serves the **largest** value first. Elements are kept in descending order.

## Setup

The class is header-only. Linking to `DSALib` adds its include path:

```cmake
target_link_libraries(YourApp PRIVATE DSALib)
```

## Common Operations

| Operation | What it does |
| :--- | :--- |
| `Enqueue(v)` | Insert in sorted position |
| `Dequeue()` | Remove and return the largest value |
| `Front()` | Return a copy of the largest value |
| `Size()` / `IsEmpty()` | Query the state |
| `Display()` | Print in priority order |

## Example

```cpp
#include <iostream>
#include "SDecendingPriorityQT.h"

using namespace DSA::Collection;

int main()
{
    SDecendingPriorityQT<int> queue;
    queue.Enqueue(30);
    queue.Enqueue(10);
    queue.Enqueue(20);
    queue.Display();

    std::cout << "Front: " << queue.Front() << ", size: " << queue.Size() << "\n";

    while (!queue.IsEmpty())
    {
        std::cout << queue.Dequeue() << " ";
    }
    std::cout << "\n";
    return 0;
}
```

Output:

```text
E0=30	E1=20	E2=10
Front: 30, size: 3
30 20 10
```

## Notes

* `Dequeue()` and `Front()` on an empty queue throw `std::out_of_range`.
* `Enqueue()` is O(n). `Dequeue()` and `Front()` are O(1).
* Equal values are served in the order they were added.
* `T` must support `>` and `>=`.
* For the opposite order, use [SAssendingPriorityQT](Usage_SAssendingPriorityQT.md).
