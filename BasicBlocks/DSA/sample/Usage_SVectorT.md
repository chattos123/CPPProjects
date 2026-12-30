# Using `SVectorT`

A growable array of any type `T`, with iterators for range-based `for` and standard algorithms.

## Setup

The class is header-only. Linking to `DSALib` adds its include path:

```cmake
target_link_libraries(YourApp PRIVATE DSALib)
```

## Common Operations

| Operation | What it does |
| :--- | :--- |
| `push_back(v)` | Append a value |
| `pop_back()` | Remove the last value |
| `[i]` | Read or write an element, bounds-checked |
| `at(i)` | Return a **copy** of an element, bounds-checked |
| `reserve(n)` | Allocate capacity up front |
| `resizeSize(n)` | Change the number of elements |
| `begin()` / `end()` | Iterate |
| `a + b` | New vector holding `a` followed by `b` |

## Example

```cpp
#include <algorithm>
#include <iostream>
#include <string>
#include "SVectorT.h"

using namespace DSA::Collection;

int main()
{
    SVectorT<std::string> names;
    names.reserve(4);
    names.push_back("Mango");
    names.push_back("Apple");
    names.push_back("Cherry");
    names[0] = "Banana";

    std::sort(names.begin(), names.end());
    for (const auto& name : names)
    {
        std::cout << name << "\n";
    }

    std::cout << "Size: " << names.size() << ", capacity: " << names.capacity() << "\n";
    return 0;
}
```

Output:

```text
Apple
Banana
Cherry
Size: 3, capacity: 4
```

## Notes

* `at()`, `[]` and `pop_back()` throw `std::out_of_range` on a bad index or an empty vector.
* `at()` returns a copy, so use `[]` to modify an element.
* `T` must be default-constructible and copy-assignable.
* After growing with `resizeSize()`, set the new elements before reading them. For types such as `int` they are uninitialised.
