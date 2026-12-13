# Lab 2.1: Data Types and Memory Segments

## Aim
To check how much memory each data type uses and where different variables are stored.

## Commands

```bash
gcc sizes.c -o sizes && ./sizes
gcc addresses.c -o addresses && ./addresses
gcc pointer.c -o pointer && ./pointer
```

## Data type sizes

```
=== Data Type Sizes on This System ===

char:         1 bytes
int:          4 bytes
float:        4 bytes
double:       8 bytes
long:         8 bytes
unsigned int: 4 bytes
long long:    8 bytes
pointer:      8 bytes
```

**Why can `sizeof(long)` differ between 32-bit and 64-bit systems?** The C standard only sets a minimum size. 32-bit Linux uses 4 bytes for `long`, while 64-bit Linux uses 8 bytes. 64-bit Windows still uses 4.

## Addresses from one run
| Variable | Segment | Address |
|---|---|---|
| `local_var` | Stack | `0x7fff4b775e0c` |
| `*heap_var` | Heap | `0x588cb71fe010` |
| `bss_var` | BSS | `0x588c90aed01c` |
| `local_static` | Data | `0x588c90aed014` |
| `global_var` | Data | `0x588c90aed010` |

The stack has the highest addresses and the data segment has the lowest. The difference between the stack variable and the heap block was 43373068516860 bytes. The addresses change on each run because of address space layout randomisation (ASLR).

## Code

### `sizes.c`

```c
#include <stdio.h>

int main() {
    printf("=== Data Type Sizes on This System ===\n\n");
    printf("char:         %zu bytes\n", sizeof(char));
    printf("int:          %zu bytes\n", sizeof(int));
    printf("float:        %zu bytes\n", sizeof(float));
    printf("double:       %zu bytes\n", sizeof(double));
    printf("long:         %zu bytes\n", sizeof(long));
    printf("unsigned int: %zu bytes\n", sizeof(unsigned int));
    printf("long long:    %zu bytes\n", sizeof(long long));
    printf("pointer:      %zu bytes\n", sizeof(int*));
    return 0;
}

```

### `addresses.c`

```c
#include <stdio.h>
#include <stdlib.h>

int global_var = 150;   // Data segment
int bss_var;            // BSS segment

int main() {
    int local_var = 30;             // Stack
    static int local_static = 20;   // Data segment

    int *heap_var = (int *)malloc(sizeof(int));   // Heap
    if (heap_var == NULL) return 1;
    *heap_var = 500;

    printf(".......Variable Addresses.......\n\n");
    printf("global_var:   %p (Data)\n", (void*)&global_var);
    printf("bss_var:      %p (BSS)\n", (void*)&bss_var);
    printf("local_var:    %p (Stack)\n", (void*)&local_var);
    printf("local_static: %p (Data)\n", (void*)&local_static);
    printf("heap_var ptr: %p (Stack - pointer)\n", (void*)&heap_var);
    printf("*heap_var:    %p (Heap - data)\n", (void*)heap_var);
    printf("\nStack - Heap difference: %lu bytes\n",
           (unsigned long)&local_var - (unsigned long)heap_var);

    free(heap_var);
    return 0;
}

```

### `pointer.c`

```c
#include <stdio.h>
#include <stdlib.h>

int main() {
    int *forheap;                             // pointer lives on the stack
    forheap = (int *)malloc(sizeof(int));     // memory on the heap
    if (forheap == NULL) return 1;
    *forheap = 30;

    printf("Address of pointer (STACK): %p\n", (void *)&forheap);
    printf("Address of data (HEAP):     %p\n", (void *)forheap);
    printf("Value stored:               %d\n", *forheap);

    free(forheap);
    return 0;
}

```

## Screenshots

**Screenshot 2026-12-13 215254**

![Screenshot 2026-12-13 215254](<screenshots/Screenshot 2026-12-13 215254.png>)

**Screenshot 2026-12-13 215320**

![Screenshot 2026-12-13 215320](<screenshots/Screenshot 2026-12-13 215320.png>)

**Screenshot 2026-12-13 215350**

![Screenshot 2026-12-13 215350](<screenshots/Screenshot 2026-12-13 215350.png>)
