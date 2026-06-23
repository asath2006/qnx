#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int server_socket, client_socket;
    char buffer[1024];

    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;


    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket < 0)
    {
        printf("Socket creation failed\n");
        exit(1);
    }

    printf("Socket created successfully\n");

   
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

  
    if (bind(server_socket, (struct sockaddr*)&server_addr,
             sizeof(server_addr)) < 0)
    {
        printf("Bind failed\n");
        exit(1);
    }

    printf("Bind successful\n");

 
    if (listen(server_socket, 5) == 0)
        printf("Server listening...\n");
    else
        printf("Listen failed\n");
    addr_size = sizeof(client_addr);

    client_socket = accept(server_socket,
                           (struct sockaddr*)&client_addr,
                           &addr_size);

    if (client_socket < 0)
    {
        printf("Accept failed\n");
        exit(1);
    }

    printf("Client connected\n");

    recv(client_socket, buffer, sizeof(buffer), 0);

    printf("Message from client: %s\n", buffer);

    close(client_socket);
    close(server_socket);

    return 0;
}
