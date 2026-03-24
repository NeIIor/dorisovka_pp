# dorisovka_pp — geometry primitives plugin (geomprim)

**README (English)** · [Русская версия: README.ru.md](README.ru.md)

CMake project **geomprim**: a **shared library** that implements a **CUM / PP tool plugin** (`cum::PPToolPlugin`) — drawing tools for geometric primitives on a `pp::Canvas` (DR4-backed UI).

**Repository:** [github.com/NeIIor/dorisovka_pp](https://github.com/NeIIor/dorisovka_pp)

---

## Table of contents

1. [Overview](#overview)
2. [Tools provided](#tools-provided)
3. [Repository layout](#repository-layout)
4. [Dependencies](#dependencies)
5. [Build](#build)
6. [Plugin entry point](#plugin-entry-point)
7. [Notes and limitations](#notes-and-limitations)

---

## Overview

The plugin class **GeomPrimBack** (`include/geom_prim_back.hpp`) registers a set of interactive tools (rectangle, circle, arrow, line, text, heart, image import, print screen). Shapes inherit from `pp::Shape` and use the DR4 API (`dr4::Rectangle`, `dr4::Circle`, textures, events) supplied by the host application and the shared interface headers from the **mipt-ded-zemax** submodule.

---

## Tools provided

| Tool (class) | Role |
|--------------|------|
| `RectangleTool` | Draw and edit axis-aligned rectangles |
| `CircleTool` | Circles / ellipses |
| `ArrowTool` | Arrows |
| `LineTool` | Segments / lines |
| `TextTool` | Text labels |
| `HeartTool` | Heart-shaped primitive |
| `ImageTool` | Load image via dialog (uses **stb** for decoding) |
| `PrintScreenTool` | Capture / export screen region |

Exact behavior is implemented in `source/geom_prim*.cpp`, `source/image.cpp`, `source/print_screen.cpp`.

---

## Repository layout

| Path | Role |
|------|------|
| `CMakeLists.txt` | Builds shared library `geomprim`, C++17, optional ASan/UBSan in **Debug** |
| `include/` | Plugin backend, tools, shapes (`geom_prim.hpp`, `geom_prim_tools.hpp`, `image.hpp`, etc.) |
| `source/` | Implementations |
| `mipt-ded-zemax/` | **Git submodule** — CUM / PP / DR4 interface headers (and related sources upstream) |
| `stb/` | **Git submodule** — [nothings/stb](https://github.com/nothings/stb) (e.g. image loading) |

---

## Dependencies

- **CMake** 3.20 or newer  
- **C++17** (GCC / Clang)  
- Initialized **submodules** (`mipt-ded-zemax`, `stb`)  
- A **host application** that loads the `.so` or `.dll`, provides DR4 windowing, and registers the plugin via CUM (this `CMakeLists.txt` does not link SFML in the plugin; rendering uses the DR4 abstraction from the interface tree)

---

## Build

```bash
git submodule update --init --recursive

cmake -B build -S . -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=g++
cmake --build build
```

The shared library target name follows the project: **geomprim** (see `add_library` in `CMakeLists.txt`).

**Debug** builds enable **AddressSanitizer / LeakSanitizer / UBSan** (see `target_compile_options`).

---

## Plugin entry point

The library exports a C function (macro from `cum/plugin.hpp`):

```cpp
extern "C" cum::Plugin* CreatePlugin();
```

It constructs **GeomPrimBack**, which implements `CreateTools(pp::Canvas*)` and returns the tool list used by the editor.

---

## Notes and limitations

- **Font path** for some UI text is hard-coded in `include/geom_prim.hpp` (`kFontFileName`). Adjust for your distro or ship fonts next to the binary if paths differ.  
- Submodule **mipt-ded-zemax** URL in `.gitmodules` may point to a course mirror; keep the commit your tree expects when cloning fresh.  
- **stb** is vendored as a submodule; pin the revision you test with.
