# TinyOS Lab

An educational operating-systems laboratory written in **C++20**.

The first milestone is a portable host-side kernel simulator so its core ideas can be built and tested with ordinary CMake and MSVC on Windows. It is **not yet a bootable operating system**; hardware boot, interrupts, and device drivers are planned milestones.

## Current features

- Fixed-size page-based physical memory model
- Page allocation and release with validation
- Small interactive kernel-monitor shell
- Automated tests for memory management
- CMake build; MSVC, GCC, and Clang

## Build

```powershell
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Run the monitor:

```powershell
build\Debug\tinyos.exe
```

Commands: `help`, `mem`, `alloc`, `free <page-id>`, `clear`, `exit`.

## Mini-projects

The repository also contains independent experiments in [`mini-projects/`](mini-projects/README.md): a hex viewer, a Brainfuck interpreter, and a terminal implementation of Conway's Game of Life. Each has its own CMake project and can be built separately.

## Roadmap

1. [x] Physical page allocator model
2. [x] Kernel monitor shell
3. [ ] Process and cooperative scheduler model
4. [ ] Virtual address spaces and paging model
5. [ ] Interrupt and device abstractions
6. [ ] Optional bootable x86_64 target

## Design principles

- Keep the first implementation small and understandable.
- Test kernel subsystems independently of the shell.
- Make the simulator portable before introducing architecture-specific code.
- Clearly distinguish simulation from real hardware/kernel functionality.

## License

MIT. See [LICENSE](LICENSE).
