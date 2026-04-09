#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sock, total_frames;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE] = {0};
    int frame = 0;

    // Socket setup and connection
    sock = socket(AF_INET, SOCK_STREAM, 0);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);
    connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

    printf("Enter the total number of frames to send: ");
    scanf("%d", &total_frames);
    printf("\n");

    // Stop-and-Wait Logic
    while (frame < total_frames) {
        // Send current frame
        snprintf(buffer, sizeof(buffer), "%d", frame);
        send(sock, buffer, strlen(buffer), 0);
        
        // Wait for ACK
        memset(buffer, 0, BUFFER_SIZE);
        if (read(sock, buffer, BUFFER_SIZE) > 0) {
            printf("Server replied: %s\n", buffer);
            frame++; // Move to next frame only upon receiving ACK
        } else {
            printf("Timeout. Retransmitting frame %d\n", frame);
        }
    }

    printf("\nTransmission complete.\n");
    close(sock);
    return 0;
}