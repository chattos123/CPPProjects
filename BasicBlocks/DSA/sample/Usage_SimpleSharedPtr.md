# Using `SimpleSharedPtr`

A smart pointer that lets several owners share one object of type `T`. The object is deleted when the last owner is gone.

## Setup

The class is header-only. Linking to `DSALib` adds its include path:

```cmake
target_link_libraries(YourApp PRIVATE DSALib)
```

## Common Operations

| Operation | What it does |
| :--- | :--- |
| `SimpleSharedPtr<T> p(new T(...))` | Take ownership of a new object |
| `SimpleSharedPtr<T> q(p)` / `q = p` | Share the object with another owner |
| `*p` / `p->member` | Use the object |
| `Get()` | Raw pointer, without giving up ownership |
| `UseCount()` | Number of owners, or 0 if empty |
| `if (p)` | Check that the pointer owns an object |

## Example

```cpp
#include <iostream>
#include <string>
#include "SimpleSharedPtr.h"

using namespace DSA::SmartPointers;

int main()
{
    SimpleSharedPtr<std::string> first(new std::string("settings"));
    {
        SimpleSharedPtr<std::string> second(first); // Both own the string
        second->append(".ini");
        std::cout << "Owners: " << first.UseCount() << "\n";
    } // second is gone, but the string stays alive

    std::cout << "Owners: " << first.UseCount() << "\n";
    std::cout << "File: " << *first << "\n";
    return 0;
} // first is the last owner, so the string is deleted here
```

Output:

```text
[SimpleSharedPtr] Resource acquired. Initial use_count: 1
[SimpleSharedPtr] Copied. use_count incremented to: 2
Owners: 2
Owners: 1
File: settings.ini
[SimpleSharedPtr ControlBlock] Reference count hit 0. Deleting address <address>
```

## Notes

* The lines in square brackets are log messages from the class itself. `<address>` changes on every run.
* Create further owners by copying a `SimpleSharedPtr`. Creating two from the same raw pointer deletes the object twice.
* Using `*` or `->` on an empty pointer is undefined behavior.
* The owner count is atomic, but access to the object itself is not synchronized between threads.
* Two objects that own each other are never deleted. Use [SimpleWeakPtr](Usage_SimpleWeakPtr.md) for one of the two directions.

### Known issues

These are tracked in [fix_note.md](../../fix_note.md).

* **Do not construct one from `std::move(p)`.** The move constructor ends the program. This also affects containers that move their elements, such as `std::vector`. Copy the pointer instead.
* Do not assign from a pointer stored inside the managed object, as in `head = head->next`. It reads freed memory.
* `SimpleSharedPtr<Base>` needs `Base` to have a virtual destructor if it holds a derived object.
* Do not use `SimpleSharedPtr<char>`. The log messages treat the pointer as a C string.
