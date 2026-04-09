#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define PORT 8080
#define MAX 80

int main() {
    int sockfd, total_frames, window_size;
    struct sockaddr_in servaddr;
    char buff[MAX];
    struct timeval timeout;

    // Socket setup and connection
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    servaddr.sin_port = htons(PORT);
    connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));

    // Set receive timeout for the socket (crucial for GBN)
    timeout.tv_sec = 2; [cite: 729]
    timeout.tv_usec = 0; [cite: 730]
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, (const char *)&timeout, sizeof(timeout)); [cite: 658]

    printf("Enter number of frames: ");
    scanf("%d", &total_frames); [cite: 738, 739]
    printf("Enter window size: ");
    scanf("%d", &window_size); [cite: 740, 741]
    printf("\n");

    int base = 0, next_seq = 0, ack;

    // GBN Sliding Window Logic
    while (base < total_frames) {
        // Send packets up to the window size
        while (next_seq < base + window_size && next_seq < total_frames) {
            bzero(buff, sizeof(buff));
            snprintf(buff, sizeof(buff), "%d", next_seq);
            send(sockfd, buff, sizeof(buff), 0);
            printf("Sent Frame %d\n", next_seq);
            next_seq++;
        }

        bzero(buff, sizeof(buff));
        int n = recv(sockfd, buff, MAX, 0); [cite: 680]

        if (n > 0) {
            ack = atoi(buff); [cite: 681]
            if (ack >= base) {
                // Slide window forward based on cumulative ACK
                base = ack + 1; 
            }
        } else {
            // Timeout occurred: Reset next_seq to base to resend the entire unacked window
            printf("Timeout! Resending window starting from %d\n", base); [cite: 700]
            next_seq = base; 
        }
    }

    // Terminate connection cleanly
    strcpy(buff, "Exit"); [cite: 689]
    send(sockfd, buff, sizeof(buff), 0);
    
    printf("\nTransmission complete.\n");
    close(sockfd);
    return 0;
}