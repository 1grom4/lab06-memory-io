#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define SIZE (100 * 1024 * 1024)
#define PAGE 4096

void show_memory(const char *stage)
{
    FILE *file = fopen("/proc/self/status", "r");
    char line[256];

    printf("\n--- %s ---\n", stage);

    if (file == NULL) {
        perror("fopen");
        return;
    }

    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "VmSize:", 7) == 0 ||
            strncmp(line, "VmRSS:", 6) == 0) {
            printf("%s", line);
        }
    }

    fclose(file);
}

int main(void)
{
    show_memory("Before malloc");

    char *memory = malloc(SIZE);

    if (memory == NULL) {
        perror("malloc");
        return 1;
    }

    show_memory("After malloc");

    for (size_t i = 0; i < SIZE; i += PAGE) {
        memory[i] = 1;
    }

    show_memory("After touching pages");

    free(memory);
    return 0;
}
