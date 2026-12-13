# Lab 3.1: Text and Data Segments with GDB

## Aim
To find where code, read-only strings and initialised global data sit in memory.

## Commands

```bash
gcc -g demo2.c -o demo2
gdb ./demo2
break 22
run
info files
print &data_global_var
x/wx &data_global_var
print text_string_literal
x/s text_string_literal
print &text_string_literal
x/4bx &data_global_var
continue
quit
```

## Results
| Section | Start | End |
|---|---|---|
| `.text` | `0x56902b9fc080` | `0x56902b9fc20f` |
| `.rodata` | `0x56902b9fd000` | `0x56902b9fd0e8` |
| `.data` | `0x56902b9ff000` | `0x56902b9ff020` |
| `.bss` | `0x56902b9ff020` | `0x56902b9ff028` |

- `data_global_var` is at `0x56902b9ff010`, inside `.data`.
- The string is at `0x56902b9fd008`, inside `.rodata`.
- `check_execution` works out to `0x56902b9fc169` for this run (load address plus its offset from `nm`), inside `.text`.

## Verification questions
- **Architecture:** x86-64 (`elf64-x86-64`): 64-bit addresses, little-endian.
- **Data vs function:** the function in `.text` sits lower than the variable in `.data`.
- **Line 22 vs 23:** line 22 is only a comment, so GDB stops at the next line with code.
- **`.data` vs `.bss`:** `.data` is lower.

## Byte order
`0x12345678` is stored as `78 56 34 12`, lowest byte first, so the system is **little-endian**. `x/wx` shows `0x12345678` because GDB puts the four bytes back together as one number.

## Why keep `.text` and `.rodata` apart?
Both are read-only, but only `.text` may be executed. Keeping constants on non-executable pages stops data being run as code, and keeps the instruction cache for instructions.

## Code

### `demo2.c`

```c
#include <stdio.h>

// 1. Data Section (Initialized global data)
int data_global_var = 0x12345678;

// 2. RoData Section (Read-only string constant literal)
const char *text_string_literal = " Text_Segment_Verification";

// 3. Text Section (Function execution code block)
void check_execution() {
    printf("Executing within the text segment instruction block.\n");
}

int main() {
    printf("Addresses:\n");
    printf("Data (Global Initialized): %p\n", (void*)&data_global_var);
    printf("Text String (ROData): %p\n", (void*)text_string_literal);
    printf("Text Code (Function): %p\n", (void*)&check_execution);

    check_execution();

    // Breakpoint here to inspect text and data layers
    printf("Ready for Text/Data segment inspection!\n");
    return 0;
}

```

## Screenshots

**Screenshot 2026-12-13 221033**

![Screenshot 2026-12-13 221033](<screenshots/Screenshot 2026-12-13 221033.png>)

**Screenshot 2026-12-13 221311**

![Screenshot 2026-12-13 221311](<screenshots/Screenshot 2026-12-13 221311.png>)

**Screenshot 2026-12-13 221431**

![Screenshot 2026-12-13 221431](<screenshots/Screenshot 2026-12-13 221431.png>)

**Screenshot 2026-12-13 221530**

![Screenshot 2026-12-13 221530](<screenshots/Screenshot 2026-12-13 221530.png>)

**Screenshot 2026-12-13 221707**

![Screenshot 2026-12-13 221707](<screenshots/Screenshot 2026-12-13 221707.png>)
