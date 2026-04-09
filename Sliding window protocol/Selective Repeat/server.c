#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX 80

int main() {
    int sockfd, connfd, len;
    struct sockaddr_in servaddr, cli;
    char buff[MAX];
    int f, c, win = 8, ack, k;

    // Socket setup and connection
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));
    listen(sockfd, 5);
    len = sizeof(cli);
    connfd = accept(sockfd, (struct sockaddr *)&cli, (socklen_t*)&len);

    // Read initial start signal from client
    read(connfd, buff, sizeof(buff));

    // Simulate receiving a window of frames, picking one to "drop"
    c = rand() % (win - 1); 
    
    for (k = 0; k < win; k++) {
        if (k != c) {
            printf("Received Frame: %d\n", k);
        }
    }
    
    printf("\nFrame %d not received.\nWaiting for Frame %d...\n", c, c);
    
    // Send NACK (the missing frame number) back to client
    bzero(buff, MAX);
    snprintf(buff, sizeof(buff), "%d", c);
    write(connfd, buff, sizeof(buff));

    // Wait for the specifically retransmitted frame
    bzero(buff, MAX);
    read(connfd, buff, sizeof(buff));
    f = atoi(buff);
    
    // The manual's client logic sends ack+1, so we print f-1
    printf("Received Frame: %d\n", (f - 1)); 
    
    // End communication
    strcpy(buff, "end");
    write(connfd, buff, sizeof(buff));

    close(connfd);
    close(sockfd);
    return 0;
}