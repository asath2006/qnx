#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>


// Message structure
struct message
{
    long msg_type;
    char msg_text[100];
};


int main()
{
    key_t key;
    int msgid;

    struct message msg;


    key = ftok("queuefile", 65);


    msgid = msgget(key, 0666 | IPC_CREAT);


    if (msgid < 0)
    {
        printf("Queue creation failed\n");
        exit(1);
    }


    msg.msg_type = 1;


    strcpy(msg.msg_text, "Hello Queue");



    msgsnd(msgid,
           &msg,
           sizeof(msg.msg_text),
           0);


    printf("Message sent: %s\n", msg.msg_text);


    return 0;
}
