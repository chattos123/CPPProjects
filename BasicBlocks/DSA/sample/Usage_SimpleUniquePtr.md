# Using `SimpleUniquePtr`

A smart pointer that is the only owner of an object of type `T` and deletes it automatically. Ownership can be moved but not copied.

## Setup

The class is header-only. Linking to `DSALib` adds its include path:

```cmake
target_link_libraries(YourApp PRIVATE DSALib)
```

## Common Operations

| Operation | What it does |
| :--- | :--- |
| `SimpleUniquePtr<T> p(new T(...))` | Take ownership of a new object |
| `*p` / `p->member` | Use the object |
| `Get()` | Raw pointer, without giving up ownership |
| `std::move(p)` | Transfer ownership to another pointer |
| `Release()` | Give up ownership without deleting; the caller must delete the object |

## Example

```cpp
#include <iostream>
#include <string>
#include <utility>
#include "SimpleUniquePtr.h"

using namespace DSA::SmartPointers;

int main()
{
    SimpleUniquePtr<std::string> first(new std::string("report"));
    first->append(".txt");
    std::cout << "File: " << *first << "\n";

    SimpleUniquePtr<std::string> second(std::move(first)); // first is now empty
    std::cout << "First is empty: " << (first.Get() == nullptr ? "yes" : "no") << "\n";
    std::cout << "Second owns: " << *second << "\n";
    return 0;
} // second deletes the string here
```

Output:

```text
[SimpleUniquePtr] Resource acquired at address: <address>
File: report.txt
[SimpleUniquePtr] Ownership moved to new instance.
First is empty: yes
Second owns: report.txt
[SimpleUniquePtr] RAII cleanup: deleting address <address>
```

## Notes

* The lines in square brackets are log messages from the class itself. `<address>` changes on every run.
* There is no `operator bool`. Compare `Get()` with `nullptr` to check for an empty pointer.
* Using `*` or `->` on an empty pointer is undefined behavior.
* Do not give the same raw pointer to two smart pointers, or both will delete it.
* Arrays created with `new[]` are not supported.
* To share an object between several owners, use [SimpleSharedPtr](Usage_SimpleSharedPtr.md).

### Known issues

These are tracked in [fix_note.md](../../fix_note.md).

* Do not assign from a pointer stored inside the managed object, as in `head = std::move(head->next)`. It reads freed memory.
* Do not use `SimpleUniquePtr<char>`. The log messages treat the pointer as a C string.
