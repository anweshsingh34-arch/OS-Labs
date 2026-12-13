# Operating Systems Labs

## About this repository
This is my practical work for the Operating Systems module of BSc (Hons) Cyber Security and Ethical Hacking at Softwarica College of IT and E-Commerce (affiliated with Coventry University).

It is based on the module's lab sheets. Each lab uses small C programs to show what Linux does behind the scenes when a program is built and run: how it is linked, where its data sits in memory, and how it lives and ends as a process.

## Why it matters
Many security problems, such as buffer overflows, come from how programs use memory. Knowing where code, variables and libraries sit is a first step towards understanding those attacks and the protections against them.

## The labs
| Lab | What it is about | What I did | What it showed |
|---|---|---|---|
| [Lab 2](lab2-linking-elf) | C libraries, linking and ELF files | Built a program both ways and inspected it with `readelf` and `ldd` | A dynamic program needs `libc.so.6` at run time; a static one carries its library code inside |
| [Lab 2.1](lab2.1-datatypes-memory) | Data types and memory segments | Printed type sizes and variable addresses | Different kinds of variable are stored in different regions |
| [Lab 3](lab3-processes) | Process lifecycles | Ran programs in the background, checked their IDs and exit codes | Every program runs as a process with a PID and reports success or failure when it ends |
| [Lab 3.1](lab3.1-text-data-gdb) | Text and data segments | Paused a program in GDB and examined its memory | Code, constants and global variables are kept apart; the system is little-endian |
| [Lab 3.2](lab3.2-bss-heap-stack-gdb) | BSS, heap and stack | Read the memory map of a running program | The stack sits far above the heap, with a large gap between them |

## Key terms
| Term | Meaning |
|---|---|
| Process | A program that is running |
| Text | The program's machine code |
| Data / BSS | Global and static variables, with / without a starting value |
| Heap | Memory requested while running, using `malloc` |
| Stack | Memory for local variables and function calls |
| ELF | The file format of Linux programs |

## Tools used
- Ubuntu 26.04 in Docker, on a Windows computer (x86-64)
- `gcc` to compile, `gdb` to debug
- `readelf`, `ldd` and `ps` to inspect programs and processes
- Git and GitHub to store the work

## Folder layout
Each lab folder contains:
- `README.md`: aim, commands, results and screenshots
- `.c` files: the source code
- `screenshots/`: my terminal output

## How to run it yourself
From the repository folder, in Windows Command Prompt:

```bash
docker run -it -v "%cd%:/work" -w /work ubuntu:26.04 bash
```

Inside the container:

```bash
apt update && apt install -y build-essential gdb binutils procps file
cd lab2-linking-elf
gcc procinfo.c -o procinfo && ./procinfo
```

Each lab's README lists the rest of its commands. Memory addresses and process IDs will differ on your computer.
