#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int client_socket;
    char message[1024];

    struct sockaddr_in server_addr;

    client_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (client_socket < 0)
    {
        printf("Socket creation failed\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    
    connect(client_socket,
            (struct sockaddr*)&server_addr,
            sizeof(server_addr));

    printf("Enter message: ");
    fgets(message, sizeof(message), stdin);

    send(client_socket, message, strlen(message), 0);

    printf("Message sent\n");

    close(client_socket);

    return 0;
}
