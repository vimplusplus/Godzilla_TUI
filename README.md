<div align="center">

# Godzilla

*a radioactive terminal wrapper*

[![C++17](https://img.shields.io/badge/C%2B%2B-17-blue?logo=cplusplus&logoColor=white)](https://en.cppreference.com/w/cpp/17)
[![CMake](https://img.shields.io/badge/CMake-3.16%2B-064F8C?logo=cmake&logoColor=white)](https://cmake.org)
[![FTXUI](https://img.shields.io/badge/FTXUI-v5.0.0-00ff28)](https://github.com/ArthurSonzogni/FTXUI)
[![Windows](https://img.shields.io/badge/Windows-10_1809%2B-0078D4?logo=windows&logoColor=white)](https://github.com/vimplusplus/Godzilla_TUI)
[![Linux](https://img.shields.io/badge/Linux-any-FCC624?logo=linux&logoColor=black)](https://github.com/vimplusplus/Godzilla_TUI)
[![MIT](https://img.shields.io/badge/licence-MIT-22c55e)](LICENSE)

</div>

---

Godzilla wraps any shell — cmd, PowerShell, bash — in a CRT-style terminal with a 46-row animated Godzilla background. The shell underneath is completely untouched.

---

## Features

| | |
|---|---|
| **Animated Godzilla** | 4-frame ASCII art background: neutral stance → jaw drop → full ROAR → atomic breath. Rendered behind every shell command. |
| **Hyper-green CRT** | Phosphor burn-in, scanlines, vignette, and per-frame flicker on the entire display. |
| **Boot sequence** | Plays on launch. Godzilla rises before your shell prompt appears. |
| **Particle system** | Faint radioactive glyphs drift across the background. |
| **Skill registry** | Agentic skill content embedded at compile time from `references/`. |
| **VSCode launcher** | Open the current directory in VSCode from inside the terminal. |

---

## Architecture

```mermaid
flowchart TD
    A["Shell process\ncmd / PowerShell / bash"]
    B["PTY layer"]
    C["CellBuffer\n(terminal cell grid)"]
    D["VTParser\n(ANSI / VT100 sequences)"]
    E["FTXUI renderer\n(canvas element)"]
    F["TUIApp\n(CRT effects · Godzilla art · particles · status bar)"]

    A -->|"stdin / stdout"| B
    B -->|"raw bytes"| C
    C -->|"cell writes"| D
    D -->|"parsed cells"| E
    E -->|"canvas"| F

    subgraph Windows
      BW["ConPTY\n(Windows 10 build 1809+)"]
    end

    subgraph Linux
      BL["forkpty\n(POSIX)"]
    end

    B --- BW
    B --- BL
```

---

## How It Works

- **Child shell** — Godzilla spawns your configured shell as a child process and wires a PTY between them. The shell believes it has a real terminal.
- **PTY layer** — On Windows, `CreatePseudoConsole` (ConPTY, requires build 1809+). On Linux, `forkpty()`.
- **VT parsing** — Raw bytes from the PTY are scanned for ANSI/VT100 escape sequences (cursor movement, SGR colour, erase operations) and applied to an internal `CellBuffer` grid.
- **FTXUI render loop** — The cell grid is painted into an FTXUI canvas element at ~60 fps. Every frame is a full repaint through FTXUI's diff engine.
- **Godzilla background** — `TerryNode` composites a 4-frame, 46-row ASCII art Godzilla behind the shell output each frame. Frame advances every 0.4 s. CRT post-processing (scanlines, vignette, phosphor burn-in, flicker) is applied per-pixel.

---

## Build

> **Requirements:** C++17 compiler · CMake 3.16+ · internet connection (FTXUI fetched automatically at configure time)

### Windows

```powershell
cmake -B build
cmake --build build --config Release
.\build\Release\Godzilla.exe
```

### Linux

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/Godzilla
```

---

## Configuration

| Platform | Config file |
|---|---|
| Windows | `%APPDATA%\terry\config` |
| Linux | `~/.terry` |

```ini
shell=C:\Windows\System32\WindowsPowerShell\v1.0\powershell.exe
```

Absent file → platform default (`cmd.exe` on Windows, `/bin/bash` on Linux).

---

## Supported Platforms

| Platform | PTY driver | Shell support |
|---|---|---|
| Windows 10 build 1809+ | ConPTY | cmd, PowerShell, any `.exe` |
| Linux | forkpty | bash, zsh, fish, any POSIX shell |

---

## Project Structure

```
Godzilla/
├── CMakeLists.txt                # Build — FTXUI via FetchContent, platform sources
├── README.md
├── include/
│   ├── animations.h              # Sprite declarations
│   ├── boot_sequence.h           # Boot script declarations
│   ├── cell_buffer.h             # Internal terminal cell grid
│   ├── config.h                  # Shell path config loader
│   ├── particle_system.h         # Background particle declarations
│   ├── shell_host.h              # Platform-agnostic PTY host interface
│   ├── skill_registry.h          # Embedded skill content registry
│   ├── theme.h                   # Hyper-green colour constants
│   ├── tui_app.h                 # TUI application + Godzilla renderer
│   └── vt_parser.h               # VT100 / ANSI escape sequence parser
└── src/
    ├── main.cpp
    ├── tui_app.cpp               # TerryNode render, CRT effects, Godzilla frames
    ├── shell_host_windows.cpp    # ConPTY implementation
    ├── shell_host_posix.cpp      # forkpty implementation
    ├── vt_parser.cpp
    ├── cell_buffer.cpp
    ├── boot_sequence.cpp
    ├── particle_system.cpp
    ├── animations.cpp
    ├── background_art.cpp
    ├── vscode_launcher.cpp
    ├── skill_registry.cpp
    └── config.cpp
```

