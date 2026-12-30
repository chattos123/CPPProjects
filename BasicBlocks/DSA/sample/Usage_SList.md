# Using `SList`

A singly linked list of `int`.

## Setup

The class is compiled into `DSALib`, so link your target to it. On Windows, `DSALib.dll` must also be next to your executable:

```cmake
target_link_libraries(YourApp PRIVATE DSALib)
```

## Common Operations

| Operation | What it does |
| :--- | :--- |
| `AddElement(v)` | Append at the tail |
| `AddElementAfter(i, v)` | Insert after index `i` |
| `GetElementAt(i)` | Pointer to the node at index `i` |
| `GetLastElement()` | Pointer to the tail node |
| `DeleteElement()` | Remove the tail |
| `GetLength()` / `IsEmpty()` | Query the state |
| `Display()` | Print the contents |

## Example

```cpp
#include <iostream>
#include "SList.h"

using namespace DSA::Collection;

int main()
{
    SList list;
    list.AddElement(10);
    list.AddElement(30);
    list.AddElementAfter(0, 20); // Insert after index 0
    list.Display();

    if (psNode node = list.GetElementAt(1))
    {
        std::cout << "Index 1: " << node->m_iVal << "\n";
    }

    list.DeleteElement(); // Removes the tail (30)
    std::cout << "Last: " << list.GetLastElement()->m_iVal
              << ", length: " << list.GetLength() << "\n";
    return 0;
}
```

Output:

```text
E0=10	E1=20	E2=30

Index 1: 20
Last: 20, length: 2
```

## Notes

* **Do not copy an `SList`.** It has no deep copy, so both objects would free the same nodes. Pass it by reference, or use [SListT](Usage_SListT.md), which copies safely.
* Lookups return `nullptr` when there is no such node, so check before dereferencing.
* Negative indexes are not rejected. They are treated as index 0.
* `DSA::Collection` and `DSA::Tree` both define `sNode` and `psNode`. If a source file uses both namespaces, write the full name, such as `DSA::Collection::psNode`.
