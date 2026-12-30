# Using `SStrictBTree`

A strictly binary tree of any type `T`: every node has either no children or two. It fills level by level and is **not** a search tree.

## Setup

The class is header-only. Linking to `DSALib` adds its include path:

```cmake
target_link_libraries(YourApp PRIVATE DSALib)
```

## Common Operations

| Operation | What it does |
| :--- | :--- |
| `InsertStrict(v)` | Insert a value (see the notes) |
| `DisplayInOrder()` | Print left, root, right |
| `GetCount()` / `IsEmpty()` | Query the state |
| `GetRoot()` | Pointer to the root node |

## Example

```cpp
#include <functional>
#include <iostream>
#include <queue>
#include "SStrictBTree.h"

using namespace DSA::Tree;

int main()
{
    SStrictBTree<int> tree;
    tree.InsertStrict(10); // Becomes the root
    tree.InsertStrict(20); // Becomes both children of 10
    tree.InsertStrict(30); // Becomes both children of the left 20

    tree.DisplayInOrder();
    std::cout << "Nodes: " << tree.GetCount() << "\n";
    std::cout << "Root: " << tree.GetRoot()->m_val << "\n";
    return 0;
}
```

Output:

```text
30 20 30 10 20
Nodes: 5
Root: 10
```

## Notes

* **The header does not compile at present**, with either MSVC or g++. In `SStrictBTree.h`, `left()` and `right()` repeat `template <typename T>` and the `SStrictBTree<T>::` prefix inside the class. Remove both from each method to use the class. The output above was produced with that fix applied.
* After the root, **each insert adds two nodes with the same value**, so that every node keeps zero or two children.
* Include `<queue>`, `<functional>` and `<iostream>` before `SStrictBTree.h`. The header uses them without including them.
* For sorted data and fast lookup, use [SBTree](Usage_SBTree.md).
