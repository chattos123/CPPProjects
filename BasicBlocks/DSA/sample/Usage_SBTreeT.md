# Using `SBTreeT`

A self-balancing (AVL) binary search tree of unique values of any type `T`. Insert, search and remove are O(log n), even for sorted input.

## Setup

The class is header-only. Linking to `DSALib` adds its include path:

```cmake
target_link_libraries(YourApp PRIVATE DSALib)
```

## Common Operations

| Operation | What it does |
| :--- | :--- |
| `insert(v)` | Add a value. Duplicates are ignored |
| `search(v)` | Check whether a value exists |
| `remove(v)` | Remove a value. Does nothing if it is absent |
| `height()` | Height in nodes: 0 when empty, 1 for a single node |
| `isEmpty()` | Check whether the tree is empty |
| `clear()` | Remove everything |

## Example

```cpp
#include <iostream>
#include <string>
#include "SBTreeT.h"

using namespace DSA::Tree;

struct Employee
{
    int id;
    std::string name;

    // The only operator SBTreeT needs
    bool operator<(const Employee& other) const { return id < other.id; }
};

int main()
{
    std::cout << std::boolalpha;

    SBTreeT<std::string> fruits;
    for (const char* name : {"Apple", "Banana", "Cherry"}) // Sorted input stays balanced
    {
        fruits.insert(name);
    }
    fruits.remove("Banana");
    std::cout << "Has Apple: " << fruits.search("Apple") << "\n";
    std::cout << "Has Banana: " << fruits.search("Banana") << "\n";
    std::cout << "Height: " << fruits.height() << "\n";

    SBTreeT<Employee> staff;
    staff.insert({101, "Asha"});
    staff.insert({102, "Ravi"});
    std::cout << "Has id 102: " << staff.search({102, ""}) << "\n"; // Compared by id only
    return 0;
}
```

Output:

```text
Has Apple: true
Has Banana: false
Height: 2
Has id 102: true
```

## Notes

* `T` needs a copy constructor and a `const` `operator<`. It does not need `operator==`, a default constructor or assignment.
* Two values are duplicates when neither is less than the other. In the example, two employees with the same `id` are duplicates even if their names differ.
* Use `SBTreeT<std::string>` for text. `SBTreeT<const char*>` would compare addresses, not characters.
* A tree cannot be copied. Pass it by reference.
* There is no way to list the values or get a stored value back; `search()` only returns `true` or `false`.
* See the [design document](../Documentation/SBTreeT_SDD.md) for how it works.
