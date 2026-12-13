# Lab 2: C Libraries, Linking and ELF

## Aim
To see how a C program links to the standard library, where that library lives, and how static and dynamic linking differ.

## Commands

```bash
gcc procinfo.c -o procinfo && ./procinfo
gcc -static procinfo.c -o procinfo_static
ls -lh procinfo procinfo_static
ls /usr/include/stdio.h /usr/include/unistd.h
grep "printf" /usr/include/stdio.h | head -2
find / -name "libc.so*" 2>/dev/null
readelf -h procinfo
readelf -l procinfo
readelf -d procinfo
ldd procinfo; ldd procinfo_static
```

## File sizes on my system

```
-rwxr-xr-x 1 root root  16K Dec 13 22:29 procinfo
-rwxr-xr-x 1 root root 961K Dec 13 22:29 procinfo_static
```

## Questions
**1. Header file vs shared library.** A header (`.h`) only declares functions so the compiler knows how to call them. A shared library (`.so`) holds the compiled machine code that actually runs.

**2. Static and dynamic linking.** Static linking copies the library code into the program when it is built, so the file is bigger but runs on its own. Dynamic linking stores only a reference, and the library is loaded when the program starts.

**3. ELF header.** It is the information at the start of a Linux executable: the magic bytes, 32 or 64-bit class, byte order, file type, CPU and entry point.

```bash
readelf -h procinfo   # ELF header
readelf -l procinfo   # program headers
readelf -d procinfo   # dynamic section
```

## Code

### `procinfo.c`

```c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

int main(void) {
    pid_t my_pid = getpid();
    pid_t my_ppid = getppid();

    time_t current_time = time(NULL);
    struct tm *time_info = localtime(&current_time);

    printf("=== Process Information ===\n");
    printf("My Process ID (PID): %d\n", my_pid);
    printf("Parent Process ID: %d\n", my_ppid);
    printf("Current Time: %s", asctime(time_info));
    printf("Executable Path: /proc/self/exe\n");
    return 0;
}

```

## Screenshots

**01-run**

![01-run](<screenshots/01-run.png>)

**02-size**

![02-size](<screenshots/02-size.png>)

**03-libs**

![03-libs](<screenshots/03-libs.png>)

**4**

![4](<screenshots/4.png>)

**5**

![5](<screenshots/5.png>)

**6**

![6](<screenshots/6.png>)

**7**

![7](<screenshots/7.png>)
