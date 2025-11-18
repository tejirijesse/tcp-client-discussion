#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char message[] = "Hello from Joe's TCP client";
    char buffer[2048];

    // Create TCP socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        return 1;
    }

    // Configure server address (localhost on port 8080)
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);  // Convert port to network byte order
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(sock);
        return 1;
    }

    printf("Connected to server\n");

    // Send message
    if (send(sock, message, strlen(message), 0) < 0) {
        perror("Send failed");
        close(sock);
        return 1;
    }

    printf("Sent: %s\n", message);

    // Receive server response
    int bytes_received = recv(sock, buffer, sizeof(buffer) - 1, 0);
    if (bytes_received < 0) {
        perror("Receive failed");
        close(sock);
        return 1;
    }

    buffer[bytes_received] = '\0';  // Null-terminate the response
    printf("Server response: %s\n", buffer);

    // Close the connection
    close(sock);

    return 0;
}