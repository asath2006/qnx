#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>


int main()
{
    int sockfd;
    char buffer[1024];

    struct sockaddr_in receiver_addr, sender_addr;
    socklen_t addr_size;



    sockfd = socket(AF_INET, SOCK_DGRAM, 0);


    receiver_addr.sin_family = AF_INET;
    receiver_addr.sin_port = htons(8080);
    receiver_addr.sin_addr.s_addr = INADDR_ANY;


    bind(sockfd,
         (struct sockaddr*)&receiver_addr,
         sizeof(receiver_addr));


    printf("Receiver waiting...\n");


    addr_size = sizeof(sender_addr);


    recvfrom(sockfd,
             buffer,
             sizeof(buffer),
             0,
             (struct sockaddr*)&sender_addr,
             &addr_size);


    printf("Message received: %s\n",buffer);


    close(sockfd);

    return 0;
}
