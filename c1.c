#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

int main() {
    int fd;
    char text[] = "Hello Linux";

    fd = open("test.txt", O_CREAT | O_WRONLY, 0644);

    if (fd == -1) {
        printf("File opening failed\n");
        return 1;
    }

    write(fd, text, sizeof(text) - 1);
    
    close(fd);

    printf("File created and text written successfully\n");

    return 0;
}
