# Using `SMapDictionary`

A hash map from keys `K` to values `V`, built on `std::vector` and `std::list`.

## Setup

The class is header-only. Linking to `DSALib` adds its include path:

```cmake
target_link_libraries(YourApp PRIVATE DSALib)
```

## Common Operations

| Operation | What it does |
| :--- | :--- |
| `insert(k, v)` | Add a pair, or update the value if the key exists |
| `contains(k)` | Check whether a key exists |
| `at(k)` | Reference to the value for a key |
| `erase(k)` | Remove a key. Does nothing if it is absent |
| `display()` | Print all pairs |

## Example

```cpp
#include <iostream>
#include <stdexcept>
#include <string>
#include "SMapDictionary.h"

using namespace DSA::Collection;

int main()
{
    SMapDictionary<std::string, int> ages;
    ages.insert("Ana", 30);
    ages.insert("Ben", 25);
    ages.insert("Ana", 31); // Updates the existing key
    ages.at("Ben") += 1;

    std::cout << "Ana: " << ages.at("Ana") << ", Ben: " << ages.at("Ben") << "\n";

    ages.erase("Ana");
    std::cout << std::boolalpha << "Has Ana: " << ages.contains("Ana") << "\n";
    ages.display();

    try
    {
        ages.at("Zed");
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
Ana: 31, Ben: 26
Has Ana: false
{ Ben: 26, }
Error: Key not found
```

## Notes

* `at()` throws `std::out_of_range` if the key is missing. It does not insert one.
* `display()` prints in bucket order, which is neither sorted nor insertion order.
* Inserting can rehash the table, so do not keep a reference returned by `at()` across an `insert()`.
* If you pass an initial capacity to the constructor, it must be greater than 0.
* There is no `size()` method. Use [SHashMap](Usage_SHashMap.md) if you need one or want a custom hash.
* Include `<iostream>` and `<stdexcept>` before `SMapDictionary.h`. The header uses them without including them.
