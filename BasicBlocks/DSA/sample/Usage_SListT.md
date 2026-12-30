# Using `SListT`

A singly linked list of any type `T`, with operations at both ends.

## Setup

The class is header-only. Linking to `DSALib` adds its include path:

```cmake
target_link_libraries(YourApp PRIVATE DSALib)
```

## Common Operations

| Operation | What it does |
| :--- | :--- |
| `AddElement(v)` | Append at the tail |
| `AddHead(v)` | Insert at the head |
| `AddElementAfter(i, v)` | Insert after index `i` |
| `GetHead()` / `GetElementAt(i)` / `GetLastElement()` | Pointer to a node |
| `DeleteHead()` / `DeleteElement()` | Remove the head / the tail |
| `GetLength()` / `IsEmpty()` | Query the state |
| `Display()` | Print the contents |

## Example

```cpp
#include <iostream>
#include <string>
#include "SListT.h"

using namespace DSA::Collection;

int main()
{
    SListT<std::string> list;
    list.AddElement("B");
    list.AddElement("D");
    list.AddHead("A");
    list.AddElementAfter(1, "C"); // Insert after index 1
    list.Display();

    SListT<std::string> copy = list; // Deep copy
    list.DeleteHead();
    list.DeleteElement();

    for (psNodeT<std::string> node = list.GetHead(); node != nullptr; node = node->m_next)
    {
        std::cout << node->m_val << " ";
    }
    std::cout << "\nCopy still has " << copy.GetLength() << " elements\n";
    return 0;
}
```

Output:

```text
E0=A	E1=B	E2=C	E3=D
B C
Copy still has 4 elements
```

## Notes

* Head operations are O(1). `AddElement()` and `DeleteElement()` walk the list, so they are O(n).
* Lookups return `nullptr`, and modifiers return `false`, when the position does not exist.
* The list owns its nodes. Do not `delete` a node pointer it returns.
