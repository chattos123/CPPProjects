# Using `SListStackT`

A LIFO stack of any type `T`, built on `SListT`. It has no fixed capacity.

## Setup

The class is header-only. Linking to `DSALib` adds its include path:

```cmake
target_link_libraries(YourApp PRIVATE DSALib)
```

## Common Operations

| Operation | What it does |
| :--- | :--- |
| `push(v)` | Add a value on top |
| `pop()` | Remove and return the top value |
| `top()` | Return a copy of the top value |
| `size()` / `isEmpty()` | Query the state |
| `display()` | Print from top to bottom |

## Example

```cpp
#include <iostream>
#include "SListStackT.h"

using namespace DSA::Collection;

int main()
{
    SListStackT<int> stack;
    for (int i = 1; i <= 1000; ++i) // More than SStackT can hold
    {
        stack.push(i);
    }
    std::cout << "Size: " << stack.size() << ", top: " << stack.top() << "\n";

    while (stack.size() > 3)
    {
        stack.pop();
    }
    stack.display();
    return 0;
}
```

Output:

```text
Size: 1000, top: 1000
Stack contents (top to bottom):
3
2
1
```

## Notes

* `pop()` and `top()` on an empty stack throw `std::runtime_error`.
* **Copying does not compile at present.** The copy operations call a non-const `SListT` method on a const list. Pass the stack by reference.
