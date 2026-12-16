#include <stdio.h>
#include <stdlib.h>

int global_initialized = 100;
int global_uninitialized;

static int static_initialized = 200;
static int static_uninitialized;

void example_function(void)
{
    printf("Function address:       %p\n", (void *)example_function);
}

int main(void)
{
    int local_variable = 300;
    int *heap_variable = malloc(sizeof(int));

    if (heap_variable == NULL) {
        perror("malloc");
        return 1;
    }

    *heap_variable = 400;

    printf("Global initialized:     %p\n", (void *)&global_initialized);
    printf("Global uninitialized:   %p\n", (void *)&global_uninitialized);
    printf("Static initialized:     %p\n", (void *)&static_initialized);
    printf("Static uninitialized:   %p\n", (void *)&static_uninitialized);
    printf("Local variable:         %p\n", (void *)&local_variable);
    printf("Heap allocation:        %p\n", (void *)heap_variable);

    example_function();

    free(heap_variable);
    return 0;
}
