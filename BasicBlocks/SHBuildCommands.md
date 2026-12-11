# Common `build.sh` Commands

| Goal | Command |
|--------|--------|
| **Debug with GCC** | `./build.sh -c Debug -t GCC` |
| **Release with GCC** | `./build.sh -c Release -t GCC` |
| **Debug with Clang** | `./build.sh -c Debug -t Clang` |
| **Debug + Release (GCC & Clang)** | `./build.sh -c All -t Both` |
| **Configure only** | `./build.sh -c Debug -t GCC --configure-only` |
| **Clean only** | `./build.sh --clean-only` |
| **Help** | `./build.sh -h` |

---

## Usage Examples

### Build Debug with GCC

```bash
./build.sh -c Debug -t GCC
```

### Build Release with GCC

```bash
./build.sh -c Release -t GCC
```

### Build Debug with Clang

```bash
./build.sh -c Debug -t Clang
```

### Build Debug and Release with GCC and Clang

```bash
./build.sh -c All -t Both
```

### Configure Only

```bash
./build.sh -c Debug -t GCC --configure-only
```

### Clean Build Artifacts

```bash
./build.sh --clean-only
```

### Display Help

```bash
./build.sh -h
```

---

## Option Reference

### Configuration (`-c`)

| Value | Description |
|---------|-------------|
| `Debug` | Build Debug configuration |
| `Release` | Build Release configuration |
| `All` | Build both Debug and Release |

### Toolchain (`-t`)

| Value | Description |
|---------|-------------|
| `GCC` | Build using GCC |
| `Clang` | Build using Clang |
| `Both` | Build using GCC and Clang |

---

## Typical Workflows

### Daily Development Build

```bash
./build.sh -c Debug -t GCC
```

### Release Build

```bash
./build.sh -c Release -t GCC
```

### Cross-Compiler Validation

```bash
./build.sh -c All -t Both
```

### Reconfigure Project Without Building

```bash
./build.sh -c Debug -t GCC --configure-only
```

### Clean Workspace

```bash
./build.sh --clean-only
```