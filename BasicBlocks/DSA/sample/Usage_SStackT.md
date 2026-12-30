# Using `SStackT`

A fixed-capacity LIFO stack of any type `T`, holding up to 255 elements.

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
| `isEmpty()` / `isFull()` | Query the state |
| `display()` | Print from top to bottom |

## Example

```cpp
#include <iostream>
#include <string>
#include "SStackT.h"

using namespace DSA::Collection;

int main()
{
    SStackT<std::string> history;
    history.push("home");
    history.push("search");
    history.push("results");
    history.display();

    SStackT<std::string> saved = history; // Independent copy

    std::cout << "Leaving: " << history.pop() << "\n";
    std::cout << "Now at: " << history.top() << "\n";
    std::cout << "Saved top: " << saved.top() << "\n";
    return 0;
}
```

Output:

```text
Stack contents (top to bottom):
results
search
home
Leaving: results
Now at: search
Saved top: results
```

## Notes

* `push()` on a full stack, and `pop()` or `top()` on an empty one, throw `std::runtime_error`.
* All 255 slots are stored inside the object, so `T` must be default-constructible and a stack of large objects takes a lot of memory.
