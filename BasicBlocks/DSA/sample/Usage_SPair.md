# Using `SPair`

Holds two values, possibly of different types, in the public members `first` and `second`.

## Setup

The class is header-only. Linking to `DSALib` adds its include path:

```cmake
target_link_libraries(YourApp PRIVATE DSALib)
```

## Common Operations

| Operation | What it does |
| :--- | :--- |
| `SPair<A, B>(a, b)` | Create a pair |
| `make_spair(a, b)` | Create a pair with the types deduced |
| `first` / `second` | Read or write the values |
| `==` `!=` `<` `>` `<=` `>=` | Compare `first`, then `second` |

## Example

```cpp
#include <iostream>
#include <string>
#include "SPair.h"

using namespace DSA::Basic;

int main()
{
    SPair<std::string, int> item("Pen", 10);
    item.second = 12;
    std::cout << item.first << " costs " << item.second << "\n";

    auto a = make_spair(1, 5);
    auto b = make_spair(1, 9);
    std::cout << std::boolalpha;
    std::cout << "a == b: " << (a == b) << "\n";
    std::cout << "a < b: " << (a < b) << "\n"; // first is equal, so second decides
    return 0;
}
```

Output:

```text
Pen costs 12
a == b: false
a < b: true
```

## Notes

* `make_spair("text", 1)` stores a `const char*`. Name the types, as in the example, to store a `std::string`.
* The ordering operators need `<` on both types.
