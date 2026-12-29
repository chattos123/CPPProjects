# Using `SBTree`

A self-balancing (AVL) binary search tree of unique `int` values. Insert, search and remove are O(log n), even for sorted input.

## Setup

The class is compiled into `DSALib`, so link your target to it. On Windows, `DSALib.dll` must also be next to your executable:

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
#include "SBTree.h"

int main()
{
    SBTree tree;
    for (int val : {10, 20, 30, 40, 50, 60, 70}) // Sorted input stays balanced
    {
        tree.insert(val);
    }

    std::cout << std::boolalpha;
    std::cout << "Height: " << tree.height() << "\n";
    std::cout << "Has 40: " << tree.search(40) << "\n";

    tree.remove(40);
    std::cout << "Has 40 after remove: " << tree.search(40) << "\n";

    tree.clear();
    std::cout << "Empty after clear: " << tree.isEmpty() << "\n";
    return 0;
}
```

Output:

```text
Height: 3
Has 40: true
Has 40 after remove: false
Empty after clear: true
```

## Notes

* A tree cannot be copied. Pass it by reference.
* There is no public way to list the values yet, because the traversal methods are private.
* `SBTree.h` cannot be included in the same source file as `SList.h`, because both define `sNode` and `psNode`.
* To store types other than `int`, use [`SBTreeT`](Usage_SBTreeT.md).
* See the [design document](../Documentation/SBTree_SDD.md) for how balancing works.
