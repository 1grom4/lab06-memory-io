#include <stdio.h>

int main(void)
{
    int *pointer = NULL;

    printf("Attempting to write to NULL pointer...\n");
    fflush(stdout);

    *pointer = 42;

    return 0;
}
