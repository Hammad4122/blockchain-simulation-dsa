# Build AlgoChain

Run commands from the repository root. Use a separate build directory to keep the supplied executables intact.

## Standalone console

Use a C++17 compiler. The console needs the standard library and the five core implementation files, including the logger. It has no SFML dependency.

### Windows with MinGW and PowerShell

```powershell
New-Item -ItemType Directory -Force build
g++ -std=c++17 -static cli/main.cpp blockchain.cpp block.cpp transaction.cpp merkle_tree.cpp logger.cpp -o build/console.exe
.\build\console.exe
```

Static linking avoids missing MinGW runtime DLLs. If your compiler has no static runtime, omit `-static` and add its bin directory to PATH.

### Linux with GCC

```sh
mkdir -p build
g++ -std=c++17 cli/main.cpp blockchain.cpp block.cpp transaction.cpp merkle_tree.cpp logger.cpp -o build/console
./build/console
```

Choose **8** to check for one genesis block and an empty pool. Choose **9** to exit. See the [transfer exercise](USER_GUIDE.md) for a longer check.

## Windows GUI and console with CMake

Use this path with the full repository checkout. A source archive containing only runtime DLLs lacks the headers, libraries and CMake configuration needed for compilation.

1. Install CMake 3.21 or newer, Ninja and a matching 64-bit MinGW toolchain. The Windows preset uses WinLibs GCC 15.1 UCRT POSIX SEH and Ninja in `C:/winlibs/mingw64/bin`. Check [CMakePresets.json](../CMakePresets.json) if your paths differ.
2. Confirm that the checkout includes the SFML development files under `SFML/` and the root font `ARIAL.TTF`. The preset builds both clients, so configuration needs SFML even if you select only the console target.
3. Configure, compile and start the desktop client from the output folder.

```powershell
cmake --preset windows
cmake --build --preset windows
Set-Location build
.\algochain_gui.exe
```

CMake copies the font to `build/arial.ttf`. Check that labels render and the pool opens with two demo transfers. Press Escape to return. Run `.\algochain_console.exe` from the same folder for a separate session.

For VS Code, install the Microsoft C/C++ and CMake Tools extensions. Select the Windows preset and AlgoChain GUI. Use Ctrl+Shift+B to build, F5 to debug with GDB or Ctrl+F5 to run.

The bundled static Windows libraries include SFML 2.6.2 and FreeType 2.13.3. Portions of this software are copyright (c) 2024 The FreeType Project (www.freetype.org). All rights reserved. See SFML/share/doc for licenses.
