#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BUF_SIZE 1024

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[BUF_SIZE];

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        perror("Invalid address / Address not supported");
        close(sock);
        exit(EXIT_FAILURE);
    }

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("Connection to server failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    printf("Connected to server.\n");

    double num1, num2;
    printf("Enter first number: ");
    if (scanf("%lf", &num1) != 1) {
        fprintf(stderr, "Invalid input for first number.\n");
        close(sock);
        exit(EXIT_FAILURE);
    }

    printf("Enter second number: ");
    if (scanf("%lf", &num2) != 1) {
        fprintf(stderr, "Invalid input for second number.\n");
        close(sock);
        exit(EXIT_FAILURE);
    }

    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }

    char msg[BUF_SIZE];
    snprintf(msg, sizeof(msg), "%.10g %.10g\n", num1, num2); 
    if (send(sock, msg, strlen(msg), 0) == -1) {
        perror("send failed (numbers)");
        close(sock);
        exit(EXIT_FAILURE);
    }


    memset(buffer, 0, BUF_SIZE);
    ssize_t bytes_read = recv(sock, buffer, BUF_SIZE - 1, 0);
    if (bytes_read <= 0) {
        perror("recv failed (menu)");
        close(sock);
        exit(EXIT_FAILURE);
    }
    buffer[bytes_read] = '\0';


    printf("\n--- Menu from Server ---\n%s", buffer);

    int choice;
    printf(""); 
    if (scanf("%d", &choice) != 1) {
        fprintf(stderr, "Invalid input for choice.\n");
        close(sock);
        exit(EXIT_FAILURE);
    }


    while ((c = getchar()) != '\n' && c != EOF) { }

    snprintf(msg, sizeof(msg), "%d\n", choice);
    if (send(sock, msg, strlen(msg), 0) == -1) {
        perror("send failed (choice)");
        close(sock);
        exit(EXIT_FAILURE);
    }

    memset(buffer, 0, BUF_SIZE);
    bytes_read = recv(sock, buffer, BUF_SIZE - 1, 0);
    if (bytes_read <= 0) {
        perror("recv failed (result)");
        close(sock);
        exit(EXIT_FAILURE);
    }
    buffer[bytes_read] = '\0';

    printf("\n--- Result from Server ---\n%s\n", buffer);

    close(sock);
    return 0;
}