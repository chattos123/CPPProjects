# Using `SimpleWeakPtr`

Observes an object of type `T` owned by [SimpleSharedPtr](Usage_SimpleSharedPtr.md) without keeping it alive.

## Setup

The class is header-only. Linking to `DSALib` adds its include path:

```cmake
target_link_libraries(YourApp PRIVATE DSALib)
```

## Common Operations

| Operation | What it does |
| :--- | :--- |
| `SimpleWeakPtr<T> w(shared)` | Observe the object owned by `shared` |
| `lock()` | Get a `SimpleSharedPtr` to the object, or an empty one if it is gone |
| `expired()` | Check whether the object is gone, or the pointer is empty |

## Example

```cpp
#include <iostream>
#include <string>
#include "SimpleWeakPtr.h" // Also includes SimpleSharedPtr.h

using namespace DSA::SmartPointers;

int main()
{
    SimpleSharedPtr<std::string> owner(new std::string("cache"));
    SimpleWeakPtr<std::string> observer(owner);
    SimpleWeakPtr<std::string> unused;

    std::cout << "Owners: " << owner.UseCount() << "\n"; // The observer is not counted
    std::cout << "Observer expired: " << (observer.expired() ? "yes" : "no") << "\n";
    std::cout << "Unused expired: " << (unused.expired() ? "yes" : "no") << "\n";

    if (SimpleSharedPtr<std::string> locked = observer.lock())
    {
        std::cout << "Value: " << *locked << "\n";
    }
    return 0;
}
```

Output:

```text
[SimpleSharedPtr] Resource acquired. Initial use_count: 1
Owners: 1
Observer expired: no
Unused expired: yes
Value: cache
```

## Notes

* The line in square brackets is a log message from the class itself.
* A weak pointer has no `*` or `->`. Call `lock()` and check the result before using the object.
* With several threads, do not rely on `expired()` before using the object. Use the result of `lock()`.

### Known issues

These are tracked in [fix_note.md](../../fix_note.md).

* **A weak pointer must not outlive the last owner.** Even calling `expired()` then reads freed memory. In the example, `observer` is declared after `owner`, so it is destroyed first.
* **Each successful `lock()` leaks the object**, because the new owner is counted twice. That is why the output above has no "Deleting address" line at the end.
