#include <stdio.h>
#include <pthread.h>

void *printMessage(void *arg) {
    printf("Hello Thread\n");
    return NULL;
}

int main() {
    pthread_t thread;

    pthread_create(&thread, NULL, printMessage, NULL);

    pthread_join(thread, NULL);

    return 0;
}
