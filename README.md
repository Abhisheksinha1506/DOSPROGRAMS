# DOS C Demo Programs

![dos-c-demo-programs Architecture](docs/architecture.svg)

<details>
<summary>Technical Architecture &amp; Audit Flowchart (Mermaid)</summary>

```mermaid
flowchart TB
    subgraph Entry["1. Entry & Interface (C/Assembly)"]
        UI["main.c, leaf.c"]
    end
    subgraph Core["2. Audited Code Modules"]
        Logic["POINTERLINE, fviewr, helloworld"]
    end
    subgraph Data["3. State, Assets & Integrations"]
        Store["Local Runtime"]
        Audit["[AUDIT] No automated test suite detected"]
    end
    UI -->|"Invokes / Events"| Logic
    Logic -->|"Reads / Writes"| Store
    Logic -.->|"Audit Finding"| Audit
```

</details>

## Overview

This repository contains a collection of small DOS‑based demo programs written in **C** and targeted at 16‑bit environments (Turbo C / Watcom). Each demo is a self‑contained executable that uses a shared runtime library (`leaf.c`/`leaf.h`) to interact with BIOS services for video, mouse, and file I/O.

The primary goals of the project are:
- Demonstrate low‑level graphics techniques (bitmap/PCX handling, tile rendering, line drawing).
- Show how to access hardware directly via BIOS interrupts (`int 10h`, `int 33h`).
- Provide a lightweight, portable library (`leaf`) that can be reused across many tiny programs.

## Directory Layout

```
DOS PROGRAMS/
├─ leaf.c / leaf.h        # Core runtime library (graphics, mouse, video, bitmap/PCX)
├─ main.c                # Minimal driver used by most demos (sets video mode, loads assets)
├─ *.c, *.h              # Individual demo source files (helloworld, hexedit, gameppl, …)
├─ CHARSET/              # Small utility for character‑set manipulation
├─ POINTERLINE/          # Demo that draws a pointer line
├─ WorldSim/             # Simple world simulation demo
├─ chviewr/              # Character view demo
├─ fviewr/               # File view demo (mouse support)
├─ gameppl/              # Game‑play demo
├─ helloworld/           # Classic "Hello, world!" graphics demo
├─ hexedit/              # Hex editor for binary files
├─ ide/                  # Very small IDE for DOS
├─ ipgen/                # IP address generator demo
├─ README.md             # **This file**
└─ ...                    # Additional assets and configuration files
```

## Prerequisites

- **DOS development toolchain** – Turbo C, Borland C, or Watcom C (any compiler that can generate 16‑bit DOS binaries).
- **DOSBox** (or a real DOS machine) for testing the executables.
- **Make** (optional) – the provided `Makefile` can drive compilation if your toolchain supports it.

## Building

1. Open a DOS command prompt (or DOSBox) with the appropriate compiler in `PATH`.
2. Navigate to the project root:
   ```
   cd "C:\DOS PROGRAMS"
   ```
3. Run the supplied makefile (adjust the compiler variable if needed):
   ```
   make
   ```
   This will compile `leaf.c` once and then each demo’s source files, producing `*.EXE` binaries.
4. If you prefer manual compilation, a typical command is:
   ```
   tcc /ml /O2 leaf.c demo.c -o DEMO.EXE
   ```
   - `/ml` – generates a 16‑bit tiny model binary.
   - `/O2` – optimises for speed.

## Running the Demos

1. Launch DOSBox (or a real DOS environment).
2. Mount the directory:
   ```
   mount c /path/to/DOS PROGRAMS
   c:
   ```
3. Execute any generated `.EXE` (e.g., `helloworld.exe`).
4. Press any key or the `Esc` key to return to the command prompt.

## Core Library – `leaf`

The **leaf** library abstracts the messy BIOS calls into a clean API:
- **Error handling** – `setLeafError` / `leafError`.
- **Video** – `setVideo`, `getVideoAdapter`.
- **Bitmap/PCX I/O** – `readBitmapHeader`, `readBitmapData`, `writeBitmap`, `readPaintbrushHeader`, `readPaintbrushData`.
- **Graphics primitives** – `displayImage`, `displayImageTile*`, `plotLine`.
- **Mouse** – `initMouse`, `setMousePosition`, `showMouse`, `hideMouse`, `getMouseStatus`, `redrawOnMouse`.

All demos include `leaf.h` and link against `leaf.c`. This makes it easy to drop a new demo into the repository: just include the header and call the appropriate functions.

## Adding a New Demo

1. Create a new subdirectory (e.g., `mydemo/`).
2. Add a `mydemo.c` file that includes `leaf.h` and implements a `main` function.
3. Add a rule to the `Makefile` or compile manually with the same flags used for the other demos.
4. If you use external assets (bitmap/pcx), place them next to the source and load them with the library functions.

## Known Issues / Limitations

- The code assumes a **VGA 320×200×256** mode (0x13). Switching to other modes may require additional palette handling.
- Mouse support only works on machines that provide BIOS `int 33h` services; DOSBox emulates this well, but real hardware may vary.
- No modern protection mechanisms (e.g., buffer overflow checks) – appropriate for the era but should be considered when extending the code.

## License

The original source files are public‑domain or permissively licensed. Feel free to experiment, redistribute, or incorporate the code into your own DOS projects.

---

💡 **Security:** When modifying the video mode or writing directly to video memory, always restore the original mode before the program exits to avoid leaving the terminal in an unusable state.

I have not pushed any code.
