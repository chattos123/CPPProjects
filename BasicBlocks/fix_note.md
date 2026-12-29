# Fix Notes

## 2026-12-29: Windows and Linux build warnings

All build warnings are fixed in Debug and Release. The code also compiles cleanly with stricter flags than the project uses (`-Wall -Wextra -pedantic` on GCC/Clang, `/W4` on MSVC).

| Build | Before (default flags) | After (strict flags) |
|---|---|---|
| MSVC 2022 | 35 warnings per config | 0 |
| MinGW GCC | 35 warnings per config | 0 |
| Linux x86_64 (cross-compiled with Zig's Clang) | Compile error | 0 |

### Default warnings (MSVC C4273, GCC `-Wattributes`)

- **Cause:** `MathExportMacro.h` checked for `SMATHLIB_EXPORTS`, which was never defined, so SMathLib marked its own functions as `dllimport` while being built.
- **Fix:** the header now checks `BUILDING_MATH_DLL`, which CMake already sets. The unused `MATHLIB_EXPORTS` definition was removed from `SMathLib/CMakeLists.txt`.

### Linux compile error

- **Cause:** `SCircularQT.h` used `std::forward_iterator_tag` without including `<iterator>`.
- **Fix:** added `<iterator>` and `<cstddef>` to `SCircularQT.h`, and to `SListCircularQT.h`, which had the same gap.

### Warnings shown only with strict flags

- `SMapDictionary.tpp`: constructor initializers now follow the member declaration order.
- `SAssendingPriorityQT.tpp`, `SDecendingPriorityQT.tpp`: removed the unused `prev` variable.
- `sHashTester.cpp`: removed an unused parameter name.
- `sStringTester.cpp`: marked variables used only in `assert` as `[[maybe_unused]]`, because Release builds remove the asserts.

### Testing

- The DSA tests completed without failures on MSVC and MinGW GCC, in Debug and Release.
- The math and socket tests were not run, because `main.cpp` currently selects only `TestContext::DSA`.

### Still to do

- Run `./build.sh` on a Linux machine. The Linux binaries were built but not run, and Linux GCC has not been tested.
- Look into the "Enqueue 50000 elements" test, which takes 14 to 22 seconds. It was equally slow before these fixes.
- The strict flags were used only for checking. Add them to the CMake files if they should apply to every build.
