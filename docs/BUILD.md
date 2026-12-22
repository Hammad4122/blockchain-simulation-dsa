# AlgoChain Build Scripts

## Compile GUI Application
```bash
g++ -I"SFML/include" -L"SFML/lib" main_gui.cpp gui.cpp blockchain.cpp block.cpp transaction.cpp merkle_tree.cpp logger.cpp -lsfml-graphics -lsfml-window -lsfml-system -o algochain_gui.exe
```

## Compile CLI Application  
```bash
g++ cli/main.cpp blockchain.cpp block.cpp transaction.cpp merkle_tree.cpp logger.cpp -o cli/algochain_console.exe
```

## PowerShell Build Commands

### GUI Application
```powershell
g++ -I"SFML/include" -L"SFML/lib" main_gui.cpp gui.cpp blockchain.cpp block.cpp transaction.cpp merkle_tree.cpp logger.cpp -lsfml-graphics -lsfml-window -lsfml-system -o algochain_gui.exe
```

### CLI Application
```powershell
g++ cli/main.cpp blockchain.cpp block.cpp transaction.cpp merkle_tree.cpp logger.cpp -o cli/algochain_console.exe
```

## Clean Build (Remove all executables and logs)
```powershell
Remove-Item "*.exe" -Force; Remove-Item "*.log" -Force; Remove-Item "cli/*.exe" -Force
```

## Windows build with VS Code

Open the repository root in VS Code. Use WinLibs x64 GCC 15.1 UCRT POSIX SEH with CMake, Ninja and GDB in `C:\winlibs\mingw64\bin` and the Microsoft C/C++ and CMake Tools extensions. Select the `windows` preset and AlgoChain GUI. Press Ctrl+Shift+B to build, F5 to debug or Ctrl+F5 to run. The output is in `build/`.

This checkout includes the static Windows SFML 2.6.2 libraries and FreeType 2.13.3 built with this toolchain. Portions of this software are copyright (c) 2024 The FreeType Project (www.freetype.org). All rights reserved. See SFML/share/doc for licenses.
