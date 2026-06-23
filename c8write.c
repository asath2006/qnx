#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <sys/stat.h>

int main()
{
    int fd;
    char message[] = "Hello from Named Pipe";
    mkfifo("mypipe", 0666);

    fd = open("mypipe", O_WRONLY);

    write(fd, message, strlen(message) + 1);

    printf("Message written to pipe\n");

    close(fd);

    return 0;
}
