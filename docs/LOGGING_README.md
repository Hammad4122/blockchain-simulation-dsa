# Logging and output destinations

The console and desktop clients initialize the logger at INFO. Both call `enableFile(true)` after `init()`. That changes the flag but opens no stream, so a fresh client run does not create a log file. GUI events appear in the attached terminal when one is available.

## Configure a file in a standalone client

```cpp
#include "logger.h"

int main() {
    Logger::enableConsole(true);
    Logger::enableFile(true);
    Logger::init("session.log", LogLevel::INFO);
    Logger::info("Session started", "SYSTEM");
    Logger::cleanup();
}
```

The path is relative to the process working directory. Initialization appends to an existing file. If opening fails, the logger disables file output and attempts to report a warning. Keep console output enabled while troubleshooting.

## Read an event

```text
[2026-12-22 14:03:07.042] [INFO ] [SYSTEM] Session started
```

The first field is local time with three millisecond digits. The component label is optional. The console emits ANSI colors without checking terminal capabilities. Files contain plain text.

| Threshold order | Label | Console color |
| --- | --- | --- |
| DEBUG | DEBUG | Cyan |
| INFO | INFO | White |
| WARNING | WARN | Yellow |
| ERROR | ERROR | Red |
| SUCCESS | SUCC | Green |

The threshold compares enum values. INFO hides DEBUG. SUCCESS is ordered after ERROR, so an ERROR threshold still includes SUCCESS. Use `Logger::enableConsole(false)` for file-only events after opening a file.

## Repeat the checks

From the repository root on Windows with MinGW, run

```powershell
g++ -std=c++17 -Wall -Wextra -static -I. tests/logger_test.cpp logger.cpp -o logger_test.exe
.\logger_test.exe
```

On Linux, omit `-static` and run the resulting file with `./logger_test.exe`. The [test](../tests/logger_test.cpp) uses an isolated temporary directory. It checks initialization order, append mode, millisecond formatting, component names, threshold filtering, console color, plain file output and console muting. Success prints `PASS BS-51 and BS-52` and exits with code 0.
