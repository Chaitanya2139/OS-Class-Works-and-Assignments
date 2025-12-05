#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <math.h>

#define PORT 8080
#define BUF_SIZE 1024

int main() {
    int server_fd, client_fd;
    struct sockaddr_in address;
    int opt = 1;
    socklen_t addrlen = sizeof(address);
    char buffer[BUF_SIZE];

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1) {
        perror("setsockopt failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) == -1) {
        perror("bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 5) == -1) {
        perror("listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Server started. Listening on port %d...\n", PORT);

    while (1) {
        printf("\nWaiting for a client to connect...\n");
        client_fd = accept(server_fd, (struct sockaddr *)&address, &addrlen);
        if (client_fd == -1) {
            perror("accept failed");
            continue; 
        }

        printf("Client connected.\n");

        // 1) Receive two numbers from client
        memset(buffer, 0, BUF_SIZE);
        ssize_t bytes_read = recv(client_fd, buffer, BUF_SIZE - 1, 0);
        if (bytes_read <= 0) {
            perror("recv failed for numbers");
            close(client_fd);
            continue;
        }

        double num1, num2;
        if (sscanf(buffer, "%lf %lf", &num1, &num2) != 2) {
            fprintf(stderr, "Invalid number format from client: %s\n", buffer);
            const char *err_msg = "Error: Invalid number input received by server.\n";
            send(client_fd, err_msg, strlen(err_msg), 0);
            close(client_fd);
            continue;
        }

        printf("Received numbers from client: num1 = %.4f, num2 = %.4f\n", num1, num2);

        const char *menu =
            "Choose Operation:\n"
            "1. Addition\n"
            "2. Subtraction\n"
            "3. Multiplication\n"
            "4. Division\n"
            "5. Power (num1 ^ num2)\n"
            "Enter your choice (1-5): ";
        if (send(client_fd, menu, strlen(menu), 0) == -1) {
            perror("send failed (menu)");
            close(client_fd);
            continue;
        }

        memset(buffer, 0, BUF_SIZE);
        bytes_read = recv(client_fd, buffer, BUF_SIZE - 1, 0);
        if (bytes_read <= 0) {
            perror("recv failed for choice");
            close(client_fd);
            continue;
        }

        int choice;
        if (sscanf(buffer, "%d", &choice) != 1) {
            fprintf(stderr, "Invalid choice from client: %s\n", buffer);
            const char *err_msg = "Error: Invalid operation choice.\n";
            send(client_fd, err_msg, strlen(err_msg), 0);
            close(client_fd);
            continue;
        }

        printf("Client selected operation: %d\n", choice);

        double result = 0.0;
        int valid = 1;
        char result_msg[BUF_SIZE];

        switch (choice) {
            case 1:
                result = num1 + num2;
                snprintf(result_msg, sizeof(result_msg),
                         "Result (Addition): %.4f\n", result);
                break;
            case 2:
                result = num1 - num2;
                snprintf(result_msg, sizeof(result_msg),
                         "Result (Subtraction): %.4f\n", result);
                break;
            case 3:
                result = num1 * num2;
                snprintf(result_msg, sizeof(result_msg),
                         "Result (Multiplication): %.4f\n", result);
                break;
            case 4:
                if (num2 == 0.0) {
                    snprintf(result_msg, sizeof(result_msg),
                             "Error: Division by zero is not allowed.\n");
                } else {
                    result = num1 / num2;
                    snprintf(result_msg, sizeof(result_msg),
                             "Result (Division): %.4f\n", result);
                }
                break;
            case 5:
                result = pow(num1, num2);
                snprintf(result_msg, sizeof(result_msg),
                         "Result (Power: num1 ^ num2): %.4f\n", result);
                break;
            default:
                snprintf(result_msg, sizeof(result_msg),
                         "Error: Invalid operation choice (%d). Use 1-5.\n", choice);
                valid = 0;
                break;
        }

        if (valid) {
            printf("Operation performed. %s", result_msg);
        } else {
            printf("Invalid operation requested by client.\n");
        }

        if (send(client_fd, result_msg, strlen(result_msg), 0) == -1) {
            perror("send failed (result)");
        }

        close(client_fd);
        printf("Client disconnected.\n");
    }

    close(server_fd);
    return 0;
}

