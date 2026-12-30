# Using `SListCircularQT`

A circular queue of any type `T`, built on `SListT`. It has no fixed capacity. `Rotate()` moves the front element to the back, which suits round-robin scheduling.

## Setup

The class is header-only. Linking to `DSALib` adds its include path:

```cmake
target_link_libraries(YourApp PRIVATE DSALib)
```

## Common Operations

| Operation | What it does |
| :--- | :--- |
| `PushBack(v)` / `PushFront(v)` | Add at the rear / the front |
| `PopFront()` | Remove and return the front value |
| `Rotate()` | Move the front element to the rear |
| `Contains(v)` | Check whether a value is present |
| `Size()` / `IsEmpty()` | Query the state |
| `ClearAll()` | Remove everything |
| `begin()` / `end()` | Iterate once from front to rear |

## Example

```cpp
#include <iostream>
#include <string>
#include "SListCircularQT.h"

using namespace DSA::Collection;

int main()
{
    SListCircularQT<std::string> players;
    players.PushBack("Ana");
    players.PushBack("Ben");
    players.PushBack("Cy");

    for (int turn = 1; turn <= 4; ++turn)
    {
        std::cout << "Turn " << turn << ": " << *players.begin() << "\n";
        players.Rotate();
    }

    std::cout << "Order now:";
    for (const auto& player : players)
    {
        std::cout << " " << player;
    }
    std::cout << "\nHas Ben: " << std::boolalpha << players.Contains("Ben") << "\n";
    return 0;
}
```

Output:

```text
Turn 1: Ana
Turn 2: Ben
Turn 3: Cy
Turn 4: Ana
Order now: Ben Cy Ana
Has Ben: true
```

## Notes

* `PopFront()` on an empty queue throws `std::out_of_range`.
* `PopFront()` and `PushFront()` are O(1). `PushBack()` and `Rotate()` walk to the tail, so they are O(n).
* Do not dereference `begin()` on an empty queue.
