# Using `SString`

A wide-character (`wchar_t`) string with UTF-8 conversion, case changes, tokenizing and number parsing.

## Setup

The class is compiled into `DSALib`, so link your target to it. On Windows, `DSALib.dll` must also be next to your executable:

```cmake
target_link_libraries(YourApp PRIVATE DSALib)
```

## Common Operations

| Operation | What it does |
| :--- | :--- |
| `SString(L"...")` | Create from a wide string |
| `SString::FromUtf8("...")` / `ToUtf8()` | Convert from / to UTF-8 |
| `+` / `+=` | Concatenate |
| `to_upper()` / `to_lower()` / `change_case()` / `revert()` | Return a converted copy (`revert()` reverses the text) |
| `substring(start, length)` | Return part of the string |
| `Tokenize(delimiters)` | Split into a `std::vector<SString>` |
| `match_string(L"...")` / `==` | Compare |
| `static_cast<int>(s)` / `static_cast<double>(s)` | Parse a number |
| `length()` / `[i]` / `Clear()` | Query, index, empty |

## Example

```cpp
#include <iostream>
#include "SString.h"

using namespace DSA::Basic;

int main()
{
    SString greeting(L"Hello");
    greeting += L", World";
    std::cout << greeting << " (" << greeting.length() << ")\n";
    std::cout << greeting.to_upper() << "\n";
    std::cout << greeting.substring(0, 5).revert() << "\n";

    SString csv(L"red,green,blue");
    for (const SString& token : csv.Tokenize(L","))
    {
        std::cout << "- " << token << "\n";
    }

    int number = static_cast<int>(SString(L"42"));
    std::cout << number + 1 << "\n";

    SString fromUtf8 = SString::FromUtf8("plain text");
    std::cout << fromUtf8.length() << "\n";
    return 0;
}
```

Output:

```text
Hello, World (12)
HELLO, WORLD
olleH
- red
- green
- blue
43
10
```

## Notes

* **Prefer `L"..."` literals or `FromUtf8()`.** On Windows, constructing, assigning or using `+=` with a plain `"..."` string counts the null terminator, so `SString("Hello").length()` is 6 instead of 5.
* `substring()` and `[]` throw `std::out_of_range`. Number conversions throw `std::invalid_argument` if the text does not start with a number.
* `c_charString()` returns a shared buffer that the next call overwrites. Use `ToUtf8()` to keep the result.
