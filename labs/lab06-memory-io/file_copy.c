#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

int main(int argc, char *argv[])
{
    if (argc != 3) {
        fprintf(stderr, "Usage: %s source destination\n", argv[0]);
        return 1;
    }

    int source = open(argv[1], O_RDONLY);
    if (source == -1) {
        perror("open source");
        return 1;
    }

    int destination = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (destination == -1) {
        perror("open destination");
        close(source);
        return 1;
    }

    char buffer[4096];
    ssize_t bytes_read;

    while ((bytes_read = read(source, buffer, sizeof(buffer))) > 0) {
        ssize_t total_written = 0;

        while (total_written < bytes_read) {
            ssize_t bytes_written = write(
                destination,
                buffer + total_written,
                bytes_read - total_written
            );

            if (bytes_written == -1) {
                if (errno == EINTR)
                    continue;

                perror("write");
                close(source);
                close(destination);
                return 1;
            }

            total_written += bytes_written;
        }
    }

    if (bytes_read == -1) {
        perror("read");
        close(source);
        close(destination);
        return 1;
    }

    if (close(source) == -1) {
        perror("close source");
        close(destination);
        return 1;
    }

    if (close(destination) == -1) {
        perror("close destination");
        return 1;
    }

    printf("File copied successfully: %s -> %s\n", argv[1], argv[2]);

    return 0;
}
