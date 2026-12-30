# life

Conway's Game of Life in a small terminal window. It starts with a glider and
runs for a fixed number of generations (default: 100).

## Build

```powershell
cmake -S mini-projects/life -B build/life
cmake --build build/life --config Debug
```

## Run

```powershell
build\life\Debug\life.exe 150
```

The optional argument controls the generation count. Press Ctrl+C to stop early.
