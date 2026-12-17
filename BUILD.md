# Build Instructions

## Prerequisites
* **OS:** Windows
* **Compiler & Build Tool:** MSYS2 UCRT64 (`g++` and `mingw32-make` installed)
* **Build Generator:** CMake (3.22 or higher)
* **Library:** Precompiled raylib (MinGW-w64) placed in `libs/raylib/` (`include/` and `lib/` folders)

## Environment Setup
Ensure the following folders are added to your Windows `PATH`:
* `C:\msys64\ucrt64\bin`
* `C:\Program Files\CMake\bin`

## Build & Run Commands
Open a PowerShell terminal in the project root (`ricochet/`) and run:

1. **Configure CMake (only needed once or when `CMakeLists.txt` changes):**
   ```powershell
   cmake -B build -G "MinGW Makefiles"
   ```

2. **Compile the executable:**
   ```powershell
   cmake --build build
   ```

3. **Run the application:**
   ```powershell
   .\build\ricochet.exe
   ```

## Clean Rebuild
To rebuild completely from scratch:
```powershell
Remove-Item -Recurse -Force build
cmake -B build -G "MinGW Makefiles"
cmake --build build
```
