#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main(void)
{
    int fd = open("example.txt", O_RDONLY);

    if (fd == -1) {
        perror("open");
        return 1;
    }

    printf("PID: %d\n", getpid());
    printf("Opened file descriptor: %d\n", fd);
    fflush(stdout);

    sleep(60);

    close(fd);
    return 0;
}
