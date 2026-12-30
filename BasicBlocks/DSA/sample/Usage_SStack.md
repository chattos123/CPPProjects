# Using `SStack`

A fixed-capacity LIFO stack of `int`, holding up to 255 elements.

## Setup

The class is compiled into `DSALib`, so link your target to it. On Windows, `DSALib.dll` must also be next to your executable:

```cmake
target_link_libraries(YourApp PRIVATE DSALib)
```

## Common Operations

| Operation | What it does |
| :--- | :--- |
| `push(v)` | Add a value on top |
| `pop()` | Remove and return the top value |
| `top()` | Return the top value without removing it |
| `isEmpty()` / `isFull()` | Query the state |

## Example

```cpp
#include <iostream>
#include <stdexcept>
#include "SStack.h"

using namespace DSA::Collection;

int main()
{
    SStack stack;
    stack.push(10);
    stack.push(20);
    stack.push(30);
    std::cout << "Top: " << stack.top() << "\n";

    while (!stack.isEmpty())
    {
        std::cout << stack.pop() << " ";
    }
    std::cout << "\n";

    try
    {
        stack.pop();
    }
    catch (const std::runtime_error& e)
    {
        std::cout << "Error: " << e.what() << "\n";
    }
    return 0;
}
```

Output:

```text
Top: 30
30 20 10
Error: Stack underflow
```

## Notes

* `push()` on a full stack, and `pop()` or `top()` on an empty one, throw `std::runtime_error`.
* For other element types use [SStackT](Usage_SStackT.md). For no fixed limit use [SListStackT](Usage_SListStackT.md).
