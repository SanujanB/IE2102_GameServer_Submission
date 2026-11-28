#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {

    int client_fd;

    client_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (client_fd < 0) {
        perror("socket");
        return 1;
    }
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(55555);
  
    if (inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        return 1;
    }

    if (connect(client_fd, (struct sockaddr *)&server_addr,
        sizeof(server_addr)) < 0) {
        perror("connect");
        return 1;
    }

    printf("Connected to Game Server!\n");
    char player_name[50];
    printf("Enter your name: ");
    fgets(player_name, sizeof(player_name), stdin);
    player_name[strcspn(player_name, "\n")] = '\0';   
    send(client_fd, player_name, strlen(player_name), 0);
    char buffer[100];
    int bytes_received;

    bytes_received = recv(client_fd, buffer, sizeof(buffer) - 1, 0); 

    if (bytes_received > 0) {
    buffer[bytes_received] = '\0';
    printf("%s\n", buffer);
    }
    if (strstr(buffer, "waiting list") != NULL) {
    while (strstr(buffer, "Math Question:") == NULL) {
        bytes_received = recv(client_fd, buffer, sizeof(buffer) - 1, 0);

        if (bytes_received <= 0) {
            close(client_fd);
            return 1;
        }

        buffer[bytes_received] = '\0';
        printf("%s\n", buffer);
    }
}


    char answer[20];

    printf("Enter your answer: ");
    fflush(stdout);
    fgets(answer, sizeof(answer), stdin);
    answer[strcspn(answer, "\n")] = '\0';
    send(client_fd, answer, strlen(answer), 0);
    
    return 0;
}
