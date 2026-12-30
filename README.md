# The Workshop

A growing collection of small, self-contained software projects, tools, simulations and browser experiments.

**Live gallery:** https://mos6502fan.github.io/for-chatgpt/

| Area | Contents |
|---|---|
| `systems/` | TinyOS Lab, a host-side OS simulator |
| `tools/` | Binary inspection tools |
| `languages/` | Esoteric language experiments |
| `simulations/` | Cellular automata |
| `web/` | Interactive browser toys |
| `python/` | Python utilities |
| `go/` | Go experiments |
| `rust/` | Rust experiments |

## Build C++ projects

```powershell
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Python tests: `python -m unittest discover -s python -p "test_*.py" -v`.

Every project has its own instructions. TinyOS is a host-side simulator, not a bootable OS. MIT licensed; see [LICENSE](LICENSE).