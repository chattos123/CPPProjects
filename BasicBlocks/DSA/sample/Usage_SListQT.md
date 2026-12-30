# Using `SListQT`

A FIFO queue of any type `T`, built on `SListT`. It has no fixed capacity and also exposes the list operations.

## Setup

The class is header-only. Linking to `DSALib` adds its include path:

```cmake
target_link_libraries(YourApp PRIVATE DSALib)
```

## Common Operations

| Operation | What it does |
| :--- | :--- |
| `Enqueue(v)` | Add at the rear |
| `Dequeue()` | Remove and return the front value |
| `GetHead()` | Pointer to the front node, or `nullptr` |
| `GetLength()` / `IsEmpty()` | Query the state |
| `Display()` | Print from front to rear |

## Example

```cpp
#include <iostream>
#include <stdexcept>
#include <string>
#include "SListQT.h"

using namespace DSA::Collection;

int main()
{
    SListQT<std::string> queue;
    queue.Enqueue("first");
    queue.Enqueue("second");
    queue.Enqueue("third");
    queue.Display();

    std::cout << "Dequeued: " << queue.Dequeue() << "\n";
    std::cout << "Front: " << queue.GetHead()->m_val
              << ", length: " << queue.GetLength() << "\n";

    SListQT<std::string> empty;
    try
    {
        empty.Dequeue();
    }
    catch (const std::out_of_range& e)
    {
        std::cout << "Error: " << e.what() << "\n";
    }
    return 0;
}
```

Output:

```text
E0=first	E1=second	E2=third
Dequeued: first
Front: second, length: 2
Error: SListQT::Dequeue - list is empty
```

## Notes

* `Dequeue()` on an empty queue throws `std::out_of_range`.
* `Dequeue()` is O(1). `Enqueue()` walks to the tail, so it is O(n).
* Method names start with a capital letter, unlike `SQueueT` and `SCircularQT`.
