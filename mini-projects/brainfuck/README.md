# brainfuck

A compact Brainfuck interpreter with 30,000 zero-initialized cells, bracket
validation, and an instruction limit to prevent accidental infinite loops.

## Build

```powershell
cmake -S mini-projects/brainfuck -B build/brainfuck
cmake --build build/brainfuck --config Debug
```

## Run

```powershell
build\brainfuck\Debug\brainfuck.exe examples\hello.bf
```

Program input is read from standard input. EOF is interpreted as a zero byte.
