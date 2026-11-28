#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define CHAT_PORT 55556

int server_fd;
FILE *log_file;
#define MAX_CHAT_CLIENTS 5

int chat_clients[MAX_CHAT_CLIENTS];
int chat_client_count = 0;

pthread_mutex_t chat_mutex = PTHREAD_MUTEX_INITIALIZER;
void add_chat_client(int client_fd)
{
    pthread_mutex_lock(&chat_mutex);

    if (chat_client_count < MAX_CHAT_CLIENTS) {
        chat_clients[chat_client_count] = client_fd;
        chat_client_count++;
    }

    pthread_mutex_unlock(&chat_mutex);
}
void broadcast_message(int sender_fd, char *message)
{
    pthread_mutex_lock(&chat_mutex);

    for (int i = 0; i < chat_client_count; i++) {
        if (chat_clients[i] != sender_fd) {
            send(chat_clients[i], message, strlen(message), 0);
        }
    }

    pthread_mutex_unlock(&chat_mutex);
}
void *handle_chat_client(void *arg)
{
    int client_fd = *(int *)arg;
    free(arg);

    printf("Chat client thread started.\n");
    char message[100];

    int bytes_received = recv(client_fd, message, sizeof(message) - 1, 0);

    if (bytes_received > 0) {
      message[bytes_received] = '\0';
      printf("Thread received: %s\n", message);
      fprintf(log_file, "Message received: %s\n", message);
      fflush(log_file);
      broadcast_message(client_fd, message);
    }
    return NULL;
}

int main()
{
  
    time_t now = time(NULL);
    struct tm *date_info = localtime(&now);
    char log_filename[50];

    strftime(log_filename, sizeof(log_filename),
             "chat_server_%Y-%m-%d.log", date_info);

    log_file = fopen(log_filename, "a");

    if (log_file == NULL) {
        perror("Could not open chat log");
        return 1;
    }

    fprintf(log_file, "Chat Server started\n");
    fflush(log_file);


    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;

    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(CHAT_PORT);
  
    if (bind(server_fd, (struct sockaddr *)&server_addr,
         sizeof(server_addr)) < 0) {
    perror("bind");
    return 1;
    }

    printf("Chat Server bound to port %d.\n", CHAT_PORT);


    if (server_fd < 0) {
        perror("socket");
        return 1;
    }

    if (listen(server_fd, 5) < 0) {
    perror("listen");
    return 1;
    }

    printf("Chat Server is listening...\n");

    printf("Chat Server socket created.\n");


    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);

  while (1){

    int client_fd = accept(server_fd,(struct sockaddr *)&client_addr,&client_len);

    if (client_fd < 0) {
      perror("accept");
      return 1;
    }

    printf("Chat client connected.\n");
    fprintf(log_file, "Chat client connected\n");
    fflush(log_file);
    add_chat_client(client_fd);
    pthread_t thread_id;

    int *client_fd_ptr = malloc(sizeof(int));
    *client_fd_ptr = client_fd;

    int result = pthread_create(&thread_id, NULL, handle_chat_client, client_fd_ptr);
    if (result != 0) {
    printf("Thread creation failed.\n");
    }
    pthread_detach(thread_id);
    }
}
