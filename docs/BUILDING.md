# Building DL X Gecko Core

## Prerequisites

- CMake 3.21+
- Qt 6.5+ (Core, Gui, Qml, Quick)
- C++20 toolchain (MSVC 2022, clang 15+, or GCC 12+)
- Gecko embedding SDK (libxul) if you plan to enable real rendering

## Linux

```bash
cmake -S . -B build -DDLX_USE_LIBXUL=OFF
cmake --build build
```

If you have Mozilla's embedding SDK available, configure it in your toolchain and enable:

```bash
cmake -S . -B build -DDLX_USE_LIBXUL=ON
cmake --build build
```

## Windows (MSVC)

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DDLX_USE_LIBXUL=OFF
cmake --build build --config Release
```

When libxul is installed, add the SDK include/library paths to your `CMAKE_PREFIX_PATH` or
inject them via a toolchain file, then flip `DLX_USE_LIBXUL=ON`.

