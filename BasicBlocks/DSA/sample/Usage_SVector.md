# Using `SVector`

A growable array of `int`. Storage doubles when it runs out of room.

## Setup

The class is compiled into `DSALib`, so link your target to it. On Windows, `DSALib.dll` must also be next to your executable:

```cmake
target_link_libraries(YourApp PRIVATE DSALib)
```

## Common Operations

| Operation | What it does |
| :--- | :--- |
| `push_back(v)` | Append a value |
| `pop_back()` | Remove the last value |
| `at(i)` / `[i]` | Read or write an element, bounds-checked |
| `size()` / `capacity()` / `empty()` | Query the state |
| `a + b` | New vector holding `a` followed by `b` |
| `display()` | Print the contents |

## Example

```cpp
#include <iostream>
#include <stdexcept>
#include "SVector.h"

using namespace DSA::Collection;

int main()
{
    SVector v;
    v.push_back(10);
    v.push_back(20);
    v.push_back(30);
    v[1] = 25;
    v.display();

    v.pop_back();
    std::cout << "Size: " << v.size() << ", first: " << v.at(0) << "\n";

    SVector other;
    other.push_back(99);
    SVector joined = v + other;
    joined.display();

    try
    {
        v.at(5);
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
[ 10 25 30 ]
Size: 2, first: 10
[ 10 25 99 ]
Error: Index out of bounds
```

## Notes

* `at()`, `[]` and `pop_back()` throw `std::out_of_range` on a bad index or an empty vector.
* Copies are deep. Moving leaves the source empty.
* For other element types, use [SVectorT](Usage_SVectorT.md).
