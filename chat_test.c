#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main()
{
    int client_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (client_fd < 0) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in server_addr;

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(55556);

    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(client_fd, (struct sockaddr *)&server_addr,
                sizeof(server_addr)) < 0) {
        perror("connect");
        return 1;
    }

    printf("Connected to Chat Server!\n");

    char message[100];

    printf("Enter message: ");
    fgets(message, sizeof(message), stdin);
    message[strcspn(message, "\n")] = '\0';
    send(client_fd, message, strlen(message), 0);

   char buffer[100];
   int bytes_received = recv(client_fd, buffer, sizeof(buffer) - 1, 0);

   if (bytes_received > 0) {
      buffer[bytes_received] = '\0';
      printf("Server reply: %s\n", buffer);
    }

    close(client_fd);

    return 0;
}
