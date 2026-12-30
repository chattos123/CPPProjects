# Fix Notes

## 2026-12-30: DSA namespaces

Every type in the DSA library is now in a namespace. Code that uses the library must add the namespace or a `using` line.

| Namespace | Types |
|---|---|
| `DSA::Basic` | `SString`, `SPair`, `STuple`, and the helpers `make_spair` and `get` |
| `DSA::Collection` | Lists, vectors, stacks, queues, priority queues, `SHashMap`, `SMapDictionary` |
| `DSA::Tree` | `SBTree`, `SBTreeT`, `SStrictBTree` |
| `DSA::SmartPointers` | `SimpleUniquePtr`, `SimpleSharedPtr`, `SimpleWeakPtr` |

- `SList.h` and `SBTree.h` can now be included in the same source file. Their `sNode` and `psNode` names used to clash.
- `DSALib` now requires C++17 and adds the smart pointer folders to the include path.
- Still open: `SStrictBTree.h` does not compile, as before. See `DSA/sample/Usage_SStrictBTree.md`.

## 2026-12-30: Smart pointer review (bugs still open)

Code review of `SimpleSharedPtr.hpp`, `SimpleUniquePtr.hpp` and `SimpleWeakPtr.hpp` in `DSA/SmartPointers/header`, and their documents in `DSA/Documentation`. The issues were found by reading the code. No tests have been run against them. Line numbers refer to the files after the `.h`/`.hpp` split and the added comment headers.

### Tests

`sUniquePtrTester`, `sSharedPtrTester` and `sWeakPtrTester` in `App/sDSATesters` cover the smart pointers.

- "Lock adds exactly one owner" reports FAILED until the `lock()` leak below is fixed.
- Tests that would crash the application report SKIPPED. After fixing the bug, set the matching flag to 1 at the top of the tester's `.cpp` file:

| Flag | Bug |
|---|---|
| `SHAREDPTR_MOVE_CTOR_FIXED` | Moving a `SimpleSharedPtr` |
| `SHAREDPTR_NESTED_ASSIGN_FIXED`, `UNIQUEPTR_NESTED_ASSIGN_FIXED` | Assigning from a pointer inside the managed object |
| `WEAKPTR_OUTLIVES_OWNER_FIXED` | Weak pointer outliving the last shared pointer |

### Crashes and memory errors

- [ ] **Moving a `SimpleSharedPtr` ends the program** (`SimpleSharedPtr.hpp:155`)
  - **Cause:** the move constructor transfers ownership, then throws from a `noexcept` function, which calls `std::terminate()`.
  - **Fix:** delete the `throw` line and the note about it in `SharedPointer_SDD.md` (line 13).
- [ ] **A weak pointer that outlives the last shared pointer uses freed memory** (`SimpleSharedPtr.hpp:60`)
  - **Cause:** `Release()` deletes the control block when `useCount` reaches 0, without checking for weak pointers.
  - **Fix:** use the counting scheme described in the next item.
- [ ] **The control block can be deleted twice** (`SimpleWeakPtr.hpp:27`)
  - **Cause:** `ReleaseWeak()` checks `weakCount` and `useCount` in two separate steps. `useCount` is already 0 while the object is being destroyed, so an object holding a weak pointer to itself, or two threads releasing together, can trigger a second delete.
  - **Fix:** start `weakCount` at 1 on behalf of all shared owners. Drop that reference after `DestroyResource()`, and delete the block only when `weakCount` reaches 0. Only adding a `weakCount == 0` check to `Release()` is not enough.
- [ ] **Assigning from a pointer inside the managed object uses freed memory** (`SimpleSharedPtr.hpp:133` and `:166`, `SimpleUniquePtr.hpp:68`)
  - **Cause:** assignment releases the old object before reading the new value. For example, `head = head->next` deletes the node that holds `next`, then reads it.
  - **Fix:** take the new value into a temporary, then swap.
- [ ] **Smart pointers to `char` read past their memory when logging** (`SimpleUniquePtr.hpp:26` and `:38`, `SimpleSharedPtr.hpp:33`)
  - **Cause:** `std::cout` treats a `char*` as a C string. A null `char*` is undefined behavior.
  - **Fix:** remove the logging from the headers, or cast to `const void*` before printing.

### Memory leaks

- [ ] **Every successful `lock()` leaks the object** (`SimpleWeakPtr.hpp:143`)
  - **Cause:** `lock()` raises `useCount`, then the `SimpleSharedPtr(T*, SharedControlBlock*)` constructor raises it again.
  - **Fix:** make that constructor private and have it take over the reference without incrementing.
- [ ] **The object leaks if the control block cannot be allocated** (`SimpleSharedPtr.hpp:93`)
  - **Cause:** the constructor does not handle an exception from `new TypedControlBlock<T>(ptr)`.
  - **Fix:** catch it, delete `ptr`, and rethrow.

### Documentation

- [ ] **Wrong claim about deleting derived objects** (`SharedPointer_SDD.md:23`)
  - **Cause:** the document says `SimpleSharedPtr<Base>` safely deletes a `Derived` object without a virtual destructor. The control block stores a `Base*`, so this is undefined behavior.
  - **Fix:** add a constructor template that takes `Y*` and creates `TypedControlBlock<Y>`, or remove the claim.

### Restructuring still to do

- [x] Split each `.hpp` file into `.h` and `.hpp`. Template definitions must stay in headers.
- [x] Rename the namespace from `CPPLegacyDemo` to `DSA::SmartPointers` in the code and the three SDD class diagrams.
- [x] Add `SmartPointers/header` to the include directories in `DSA/CMakeLists.txt` (line 12), so code linking `DSALib` can include the headers by name.
- [ ] Use `DSA_API` only on `SharedControlBlock`, the one non-template class. If its members move to a `.cpp` file, add that file to `DSALib`.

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
