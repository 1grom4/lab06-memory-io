#include <stdio.h>
#include <unistd.h>

int main(void)
{
    long size = sysconf(_SC_PAGESIZE);

    if (size == -1) {
        perror("sysconf");
        return 1;
    }

    printf("Page size: %ld bytes\n", size);
    return 0;
}