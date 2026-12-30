# hexview

A tiny binary-file inspector that prints 16 bytes per row as hexadecimal and ASCII.

## Build

```powershell
cmake -S mini-projects/hexview -B build/hexview
cmake --build build/hexview --config Debug
```

## Run

```powershell
build\hexview\Debug\hexview.exe path\to\file.bin
```

Non-printable bytes are shown as dots. The tool only reads the file.
