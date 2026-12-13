# Lab 3.2: BSS, Heap and Stack with GDB

## Aim
To find the BSS, heap and stack of a running program and read the values stored there.

## Commands

```bash
gcc -g demo.c -o demo
gdb ./demo
break 23
run
info files
print &bss_global_var
shell readelf -l demo
info proc mappings
print stack_local_var
print &stack_local_var
x/4wx $sp
print heap_ptr
x/1wd heap_ptr
continue
quit
```

## Results
| Region | Start | End |
|---|---|---|
| `.bss` | `0x5a7f6686c010` | `0x5a7f6686c018` |
| `[heap]` | `0x5a7f9e987000` | `0x5a7f9e9a8000` |
| `[stack]` | `0x7ffd408c1000` | `0x7ffd408e2000` |

- `bss_global_var` is at `0x5a7f6686c014`, inside `.bss`.
- `stack_local_var` is at `0x7ffd408df9ec` and holds 42 (`0x2a` in the `x/4wx $sp` output).
- `heap_ptr` points to `0x5a7f9e987010`, which holds 99.
- `readelf -l` shows offsets such as `0x3d98` because the program is position independent. The loader adds a base address when it runs, which gives the addresses GDB shows.

## What `x/1wd` means
`x` examines memory, `1` reads one unit, `w` makes the unit a 4-byte word, and `d` shows it as a signed decimal number.

## Post-lab questions
**1. Stack and heap.** The stack starts far above where the heap ends:

`0x7ffd408c1000 - 0x5a7f9e9a8000 = 0x257da1f19000` bytes

On x86-64 Linux the stack grows down and the heap normally grows up, so they grow into this gap from opposite ends. One snapshot shows the gap and the order; it does not by itself show the movement.

**2. Two terminals at once.** The addresses would normally be different because of ASLR. Each process also has its own virtual address space, so even equal addresses would not mean shared memory, and one process cannot read the other's variables this way.

## Code

### `demo.c`

```c
#include <stdio.h>
#include <stdlib.h>

// 1. BSS Section (Uninitialized global data, defaults to 0)
int bss_global_var;

int main() {
    // 2. Stack Section (Local variables)
    int stack_local_var = 42;

    // 3. Heap Section (Dynamically allocated memory)
    int *heap_ptr = (int *)malloc(sizeof(int));
    if (heap_ptr == NULL) {
        return 1;
    }
    *heap_ptr = 99; // Assign value to heap memory

    printf("Addresses:\n");
    printf("BSS (Global): %p\n", (void*)&bss_global_var);
    printf("Stack (Local): %p\n", (void*)&stack_local_var);
    printf("Heap (Dynamic): %p\n", (void*)heap_ptr);

    // Breakpoint here to inspect memory
    printf("Ready for GDB inspection!\n");

    free(heap_ptr);
    return 0;
}

```

## Screenshots

**Screenshot 2026-12-13 221842**

![Screenshot 2026-12-13 221842](<screenshots/Screenshot 2026-12-13 221842.png>)

**Screenshot 2026-12-13 222039**

![Screenshot 2026-12-13 222039](<screenshots/Screenshot 2026-12-13 222039.png>)

**Screenshot 2026-12-13 222120**

![Screenshot 2026-12-13 222120](<screenshots/Screenshot 2026-12-13 222120.png>)

**Screenshot 2026-12-13 222133**

![Screenshot 2026-12-13 222133](<screenshots/Screenshot 2026-12-13 222133.png>)

**Screenshot 2026-12-13 222208**

![Screenshot 2026-12-13 222208](<screenshots/Screenshot 2026-12-13 222208.png>)

**Screenshot 2026-12-13 222240**

![Screenshot 2026-12-13 222240](<screenshots/Screenshot 2026-12-13 222240.png>)

**Screenshot 2026-12-13 222312**

![Screenshot 2026-12-13 222312](<screenshots/Screenshot 2026-12-13 222312.png>)

**Screenshot 2026-12-13 222343**

![Screenshot 2026-12-13 222343](<screenshots/Screenshot 2026-12-13 222343.png>)
