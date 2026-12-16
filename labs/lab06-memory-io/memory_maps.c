#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int global_variable = 10;

int main(void)
{
    int local_variable = 20;
    int *heap_variable = malloc(sizeof(int));

    if (heap_variable == NULL) {
        perror("malloc");
        return 1;
    }

    printf("PID: %d\n", getpid());
    printf("main: %p\n", (void *)main);
    printf("Global: %p\n", (void *)&global_variable);
    printf("Heap: %p\n", (void *)heap_variable);
    printf("Stack: %p\n", (void *)&local_variable);
    fflush(stdout);

    sleep(60);

    free(heap_variable);
    return 0;
}
