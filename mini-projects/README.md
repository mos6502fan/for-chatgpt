# Mini-projects

A collection of small, independent experiments that live alongside TinyOS Lab.
Each folder is a standalone C++20 project with its own CMake build.

| Project | What it does |
|---|---|
| [hexview](hexview/) | Print a binary file as a classic hex + ASCII dump |
| [brainfuck](brainfuck/) | A small, bounded Brainfuck interpreter |
| [life](life/) | Conway's Game of Life in the terminal |

These are intentionally small: each one should be readable, buildable, and useful
without pulling dependencies into the main TinyOS Lab target.

## Build any mini-project

Run CMake from that project's directory. For example:

```powershell
cmake -S mini-projects/hexview -B build/hexview
cmake --build build/hexview --config Debug
```

The mini-projects are independent of the root TinyOS build.
