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
