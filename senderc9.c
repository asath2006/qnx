#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>


int main()
{
    int sockfd;
    char message[1024];

    struct sockaddr_in receiver_addr;


    sockfd = socket(AF_INET, SOCK_DGRAM, 0);


    receiver_addr.sin_family = AF_INET;
    receiver_addr.sin_port = htons(8080);

    receiver_addr.sin_addr.s_addr =
        inet_addr("127.0.0.1");


    printf("Enter message: ");
    fgets(message,sizeof(message),stdin);

    sendto(sockfd,
           message,
           strlen(message),
           0,
           (struct sockaddr*)&receiver_addr,
           sizeof(receiver_addr));


    printf("Message sent\n");


    close(sockfd);

    return 0;
}
