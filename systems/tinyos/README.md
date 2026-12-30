An educational host-side OS simulator in C++20. Models physical page allocation and exposes a tiny kernel monitor. It is not a bootable operating system.

Build from repository root with `cmake -S . -B build`, `cmake --build build --config Debug`, then `ctest --test-dir build -C Debug --output-on-failure`.
