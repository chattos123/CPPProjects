# Using `STuple`

Holds any number of values of different types. Read and write them by index with `get<Index>()`, from `STupleGet.h`.

## Setup

The class is header-only. Linking to `DSALib` adds its include path:

```cmake
target_link_libraries(YourApp PRIVATE DSALib)
target_compile_features(YourApp PRIVATE cxx_std_17)
```

## Common Operations

| Operation | What it does |
| :--- | :--- |
| `STuple<A, B, C>(a, b, c)` | Create a tuple |
| `get<I>(tuple)` | Reference to the element at index `I` |

## Example

```cpp
#include <iostream>
#include <string>
#include <utility>
#include "STupleGet.h" // Also includes STuple.h

using namespace DSA::Basic;

int main()
{
    STuple<int, std::string, double> employee(7, "Ana", 1500.5);
    get<2>(employee) += 100;

    std::cout << get<0>(employee) << " " << get<1>(employee)
              << " " << get<2>(employee) << "\n";

    // Copy from a const reference (see the notes)
    STuple<int, std::string, double> copy = std::as_const(employee);
    get<1>(copy) = "Ben";
    std::cout << get<1>(employee) << " / " << get<1>(copy) << "\n";
    return 0;
}
```

Output:

```text
7 Ana 1600.5
Ana / Ben
```

## Notes

* Requires C++17.
* `auto copy = employee;` does not compile when `employee` is non-const, because the forwarding constructor is chosen instead of the copy constructor. Use `std::as_const()`, as in the example.
* The index must be a compile-time constant. An index out of range is a compile error.
