#include <stdio.h>
#include <unistd.h>

int main(void)
{
    printf("PID: %d\n", getpid());
    printf("Process is running for 60 seconds...\n");
    fflush(stdout);

    sleep(60);
    return 0;
}
