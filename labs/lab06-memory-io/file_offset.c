#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main(void)
{
    char buffer[6] = {0};

    int fd = open("input.txt", O_RDONLY);

    if (fd == -1) {
        perror("open");
        return 1;
    }

    read(fd, buffer, 5);
    printf("First read: %s\n", buffer);

    for (int i = 0; i < 6; i++) {
        buffer[i] = '\0';
    }

    read(fd, buffer, 5);
    printf("Second read: %s\n", buffer);

    if (lseek(fd, 0, SEEK_SET) == -1) {
        perror("lseek");
        close(fd);
        return 1;
    }

    for (int i = 0; i < 6; i++) {
        buffer[i] = '\0';
    }

    read(fd, buffer, 5);
    printf("After lseek: %s\n", buffer);

    close(fd);
    return 0;
}
