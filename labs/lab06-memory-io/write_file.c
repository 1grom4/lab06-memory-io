#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main(void)
{
    const char *message = "Hello from write()!\n";

    int fd = open("output.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if (fd == -1) {
        perror("open");
        return 1;
    }

    ssize_t written = write(fd, message, strlen(message));

    if (written == -1) {
        perror("write");
        close(fd);
        return 1;
    }

    printf("Requested bytes: %zu\n", strlen(message));
    printf("Written bytes: %zd\n", written);

    close(fd);
    return 0;
}
