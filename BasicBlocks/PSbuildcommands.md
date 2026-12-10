# Common `build.ps1` Commands

## Quick Reference

| Goal | Command | Output Folder & Staging |
|--------|--------|--------|
| **Debug with GCC** | `.\build.ps1 -Config Debug -Toolchain GCC` | `build-debug` → `dist/gcc/bin` |
| **Release with GCC** | `.\build.ps1 -Config Release -Toolchain GCC` | `build-release` → `dist/gcc/bin` |
| **Debug with MSVC** | `.\build.ps1 -Config Debug -Toolchain MSVC` | `build-msvc-debug` → `dist/msvc/bin` |
| **Release with MSVC** | `.\build.ps1 -Config Release -Toolchain MSVC` | `build-msvc-release` → `dist/msvc/bin` |
| **Debug + Release (GCC only)** | `.\build.ps1 -Config All -Toolchain GCC` | `build-debug`, `build-release` → `dist/gcc/bin` |
| **Debug + Release (MSVC only)** | `.\build.ps1 -Config All -Toolchain MSVC` | `build-msvc-debug`, `build-msvc-release` → `dist/msvc/bin` |
| **Debug only (Both toolchains)** | `.\build.ps1 -Config Debug -Toolchain Both` | `build-debug`, `build-msvc-debug` → `dist/gcc/bin` & `dist/msvc/bin` |
| **Release only (Both toolchains)** | `.\build.ps1 -Config Release -Toolchain Both` | `build-release`, `build-msvc-release` → `dist/gcc/bin` & `dist/msvc/bin` |
| **Full build (Default)** | `.\build.ps1` | Runs `-Config All -Toolchain Both` |
| **Ninja with default compiler** | `.\build.ps1 -Config Debug -Toolchain Ninja` | `build-debug` → `dist/gcc/bin` |
| **Configure only (skip build/install)** | `.\build.ps1 -Config Debug -Toolchain GCC -ConfigureOnly` | Runs CMake configuration only and skips build/install steps |
| **Clean all outputs only** | `.\build.ps1 -CleanOnly` | Deletes `build-*`, `dist`, and `build.log`, then exits |
| **Show full help** | `.\build.ps1 -Help` or `.\build.ps1 -h` | Displays the complete script help documentation |

---

## Common Usage Examples

### Build GCC Debug

```powershell
.\build.ps1 -Config Debug -Toolchain GCC
```

### Build GCC Release

```powershell
.\build.ps1 -Config Release -Toolchain GCC
```

### Build MSVC Debug

```powershell
.\build.ps1 -Config Debug -Toolchain MSVC
```

### Build MSVC Release

```powershell
.\build.ps1 -Config Release -Toolchain MSVC
```

### Build All GCC Configurations

```powershell
.\build.ps1 -Config All -Toolchain GCC
```

### Build All MSVC Configurations

```powershell
.\build.ps1 -Config All -Toolchain MSVC
```

### Build Debug for Both Toolchains

```powershell
.\build.ps1 -Config Debug -Toolchain Both
```

### Build Release for Both Toolchains

```powershell
.\build.ps1 -Config Release -Toolchain Both
```

### Full Build (Default)

```powershell
.\build.ps1
```

Equivalent to:

```powershell
.\build.ps1 -Config All -Toolchain Both
```

### Configure Only

```powershell
.\build.ps1 -Config Debug -Toolchain GCC -ConfigureOnly
```

### Clean All Build Artifacts

```powershell
.\build.ps1 -CleanOnly
```

### Display Help

```powershell
.\build.ps1 -Help
```

or

```powershell
.\build.ps1 -h
```

---

## Output Directory Structure

```text
dist/
├── gcc/
│   └── bin/
│       ├── Debug binaries
│       └── Release binaries
│
└── msvc/
    └── bin/
        ├── Debug binaries
        └── Release binaries
```

---

## Default Behavior

Running:

```powershell
.\build.ps1
```

automatically performs:

```powershell
.\build.ps1 -Config All -Toolchain Both
```

This will:

1. Configure all required build directories.
2. Build Debug and Release variants.
3. Build using both GCC and MSVC toolchains.
4. Stage artifacts into:
   - `dist/gcc/bin`
   - `dist/msvc/bin`
5. Execute install/staging targets as configured.

---

## Build Directory Mapping

| Configuration | Toolchain | Build Directory |
|--------------|-----------|----------------|
| Debug | GCC | `build-debug` |
| Release | GCC | `build-release` |
| Debug | MSVC | `build-msvc-debug` |
| Release | MSVC | `build-msvc-release` |

---

## Cleaning

The clean operation removes:

```text
build-debug/
build-release/
build-msvc-debug/
build-msvc-release/
dist/
build.log
```

Command:

```powershell
.\build.ps1 -CleanOnly
```