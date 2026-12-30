# The Workshop

A growing collection of small, self-contained software projects, tools, simulations and browser experiments.

**[Open the live project gallery](https://mos6502fan.github.io/for-chatgpt/)** — every project has its own page and visual identity.

## Projects

| Area | Contents |
|---|---|
| `systems/` | TinyOS Lab, a host-side OS simulator |
| `tools/` | hexview, binary inspection |
| `languages/` | Brainfuck interpreter |
| `simulations/` | Conway's Game of Life |
| `python/` | jsonfmt and dupefind |
| `go/` | tinyserve, static file server |
| `rust/` | wordfreq, text analysis |
| `site/` | Project gallery and interactive browser apps |

### Browser playgrounds

- [Maze Lab](https://mos6502fan.github.io/for-chatgpt/maze-lab/)
- [Bytebeat Lab](https://mos6502fan.github.io/for-chatgpt/bytebeat/)
- [PixelForge](https://mos6502fan.github.io/for-chatgpt/pixelforge/)
- [Orbitarium](https://mos6502fan.github.io/for-chatgpt/orbitarium/)
- [TypeSprint](https://mos6502fan.github.io/for-chatgpt/typesprint/)

## Build C++ projects

```powershell
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Python tests: `python -m unittest discover -s python -p "test_*.py" -v`.

Every project has its own instructions. TinyOS is a host-side simulator, not a bootable OS. MIT licensed; see [LICENSE](LICENSE).