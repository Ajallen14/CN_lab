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
    int expected_frame = 0, received_frame, ack = -1;

    // Socket setup and connection
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));
    listen(sockfd, 5);
    len = sizeof(cli);
    connfd = accept(sockfd, (struct sockaddr *)&cli, (socklen_t*)&len);

    while (1) {
        bzero(buff, MAX);
        
        // Break if connection closed
        if (recv(connfd, buff, MAX, 0) <= 0) break;
        if (strcmp(buff, "Exit") == 0) break; [cite: 558]

        received_frame = atoi(buff);

        // Simulate a random packet drop (25% chance) to trigger GBN retransmission
        if (rand() % 4 == 0) {
            continue; 
        }

        // Check if the frame is the one we expect
        if (received_frame == expected_frame) {
            ack = expected_frame;
            expected_frame++;
        } else {
            // If out of order, send ACK for the last correctly received frame
            ack = expected_frame - 1; 
        }

        bzero(buff, MAX);
        snprintf(buff, sizeof(buff), "%d", ack);
        send(connfd, buff, sizeof(buff), 0);
    }

    close(connfd);
    close(sockfd);
    return 0;
}