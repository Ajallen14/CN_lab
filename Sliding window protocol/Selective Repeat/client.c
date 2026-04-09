#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX 80

int main() {
    int sockfd;
    struct sockaddr_in servaddr;
    char buff[MAX];
    int ack, k;

    // Socket setup and connection
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    servaddr.sin_port = htons(PORT);
    
    connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));

    // Send initial start signal
    bzero(buff, MAX);
    snprintf(buff, sizeof(buff), "0");
    write(sockfd, buff, sizeof(buff));

    // Simulate sending the full window
    printf("Frames Sending: ");
    for (k = 0; k < 8; k++) {
        printf("%d ", k);
    }
    printf("\n");

    // Receive NACK from server (indicating which frame failed)
    bzero(buff, MAX);
    read(sockfd, buff, sizeof(buff));
    ack = atoi(buff);
    
    printf("\nFrame %d not sent properly.\n", ack);
    printf("Resending Frame: %d\n", ack);

    // Resend only the requested frame
    bzero(buff, MAX);
    snprintf(buff, sizeof(buff), "%d", ack + 1); // Manual's specific logic quirk
    write(sockfd, buff, sizeof(buff));

    // Wait for final acknowledgment
    bzero(buff, MAX);
    read(sockfd, buff, sizeof(buff));
    
    if (strcmp(buff, "end") == 0) {
        printf("\nAll frames sent successfully.\nExit\n");
    }

    close(sockfd);
    return 0;
}