# Lab 3: Process Lifecycles and OS Interaction

## Aim
To write programs that interact with the Linux kernel: running in the background, reading their process IDs, returning exit codes and using standard input and output.

## Theory
A process is a program that is running. Linux gives each one a process ID (PID) and records the ID of its parent (PPID). When it ends, it returns an exit code, where 0 means success. `scanf` reads from standard input and `printf` writes to standard output.

## Process flow

```mermaid
%%{init: {'theme':'neutral'}}%%
flowchart TD
    A[Shell runs the program] --> B[Kernel creates a process with a PID]
    B --> C[Program runs, sleeps or waits for input]
    C --> D{Successful?}
    D -- Yes --> E[return 0]
    D -- No --> F[return 1]
    E --> G[Shell stores the code in $?]
    F --> G
```

## Commands

```bash
# Task 1
gcc task1_alive.c -o task1
./task1 &
ps aux | grep task1

# Task 2
gcc task2_identity.c -o task2
./task2 & sleep 1; ps -p $! -o pid,ppid,cmd

# Task 3 (run once with 5, once with -5)
gcc task3_exit.c -o task3
./task3
echo $?

# Task 4
gcc task4_input.c -o task4 && ./task4

# Task 5 (run once with 1, once with 0)
gcc task5_control.c -o task5
./task5
echo $?
```

## Code

### `task1_alive.c`

```c
#include <stdio.h>
#include <unistd.h>

int main() {
    printf("I am starting...\n");
    for (int i = 1; i <= 30; i++) {
        sleep(1);
    }
    printf("I am finished.\n");
    return 0;
}

```

### `task2_identity.c`

```c
#include <stdio.h>
#include <unistd.h>

int main() {
    pid_t my_pid = getpid();
    pid_t my_ppid = getppid();

    printf("My PID is: %d\n", my_pid);
    printf("My Parent PID is: %d\n", my_ppid);
    printf("Sleeping for 20 seconds...\n");
    sleep(20);
    return 0;
}

```

### `task3_exit.c`

```c
#include <stdio.h>

int main() {
    int num;
    printf("Enter a number (positive for success, negative for fail): ");
    scanf("%d", &num);

    if (num > 0) {
        printf("Success\n");
        return 0;
    } else {
        printf("Failure\n");
        return 1;
    }
}

```

### `task4_input.c`

```c
#include <stdio.h>

int main() {
    char name[50];
    printf("Enter your name: ");
    scanf("%s", name);
    printf("Hello, %s! Welcome to OS Class.\n", name);
    return 0;
}

```

### `task5_control.c`

```c
#include <stdio.h>
#include <unistd.h>

int main() {
    int choice;
    printf("Current PID: %d\n", getpid());
    printf("Do you want to continue? (1 for Yes, 0 for No): ");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("Continuing...\n");
        sleep(5);
        return 0;
    } else {
        printf("Exiting...\n");
        return 1;
    }
}

```

## Screenshots

**task1**

![task1](<screenshots/task1.png>)

**task2**

![task2](<screenshots/task2.png>)

**task3**

![task3](<screenshots/task3.png>)

**task4**

![task4](<screenshots/task4.png>)

**task5**

![task5](<screenshots/task5.png>)
