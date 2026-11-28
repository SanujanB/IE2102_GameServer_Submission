#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <pthread.h>

#define GAME_PORT 55555
#define WAITING 0
#define PLAYING 1

struct Player {
    int player_id;
    char player_name[50];
    int game_points;
    int status;
    int client_fd;
};
struct ClientInfo {
    int client_fd;
    int player_id;
};
struct Player players[5];
int player_count = 0;
pthread_mutex_t player_mutex = PTHREAD_MUTEX_INITIALIZER;
int game_finished = 0;
FILE *log_file;
void play_math_game(int client_fd, int player_id)
{
    int answer = 15 + 7;
    (void)answer;

    char answer_buffer[20];
    int bytes_received = recv(client_fd, answer_buffer, sizeof(answer_buffer) - 1, 0);
    if (bytes_received > 0) {
       answer_buffer[bytes_received] = '\0';

    printf("Client answer: %s\n", answer_buffer);
    int client_answer = atoi(answer_buffer);

    if (client_answer == answer) {
      if (game_finished == 1) {
          printf("Game already finished. Player did not win.\n");
          return;
      }
      printf("Correct Answer!\n");
      players[player_id - 1].game_points += 10;
      printf("Updated Game Points: %d\n", players[player_id - 1].game_points);
      game_finished = 1;
      printf("Player won! +10 points\n");
      char winner_message[100];
      snprintf(winner_message, sizeof(winner_message),
         "Player %d won the game and received 10 points!\n", player_id);

      for (int i = 0; i < player_count; i++) {
          if (players[i].client_fd > 0) {
             send(players[i].client_fd, winner_message,
                 strlen(winner_message), 0);
          }
       }

      fprintf(log_file, "Game finished: Winner ID=%d\n", player_id);
      fflush(log_file);
      fprintf(log_file, "Player won: ID=%d, Points=%d\n",
        player_id, players[player_id - 1].game_points);
      fflush(log_file);

      } else {
        printf("Wrong Answer!\n");
        fprintf(log_file, "Wrong answer: Player ID=%d\n", player_id);
        fflush(log_file);
}
 



}


}

void *handle_client(void *arg)
{
    struct ClientInfo *info = (struct ClientInfo *)arg;

    int client_fd = info->client_fd;
    int player_id = info->player_id;

    free(info);
    printf("Client handled by thread. Player ID: %d\n", player_id);
    while (player_count < 3) {
    sleep(1);
    }
    if (player_id > 3) {
      players[player_id - 1].status = WAITING;

     char wait_message[] = "Minimum 3 players are required. You are placed in the waiting list.\n";
     send(client_fd, wait_message, strlen(wait_message), 0);
     fprintf(log_file, "Player waiting: ID=%d\n", player_id);
     fflush(log_file);
      while (game_finished == 0) {
        sleep(1);
      }
    }

    players[player_id - 1].status = PLAYING;
    printf("Player %d status: PLAYING\n", player_id);
    char message[] = "Welcome to the Game!\nMath Question: What is 15 + 7?\n";
    send(client_fd, message, strlen(message), 0);

    play_math_game(client_fd, player_id);

    close(client_fd);

    pthread_mutex_lock(&player_mutex);
    player_count--;
    pthread_mutex_unlock(&player_mutex);

    printf("Player %d disconnected. Active players: %d\n", player_id, player_count);

    return NULL;
    }

int main() {

    int server_fd;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    if (server_fd < 0) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in server_addr;

    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(GAME_PORT);

    if (bind(server_fd, (struct sockaddr *)&server_addr,
             sizeof(server_addr)) < 0) {
        perror("bind");
        return 1;
    }
    if (listen(server_fd, 5) < 0) {
    perror("listen");
    return 1;
    }
   log_file = fopen("game_server.log", "a");

   if (log_file == NULL) {
      perror("fopen");
      return 1;
   }

   fprintf(log_file, "Game Server started\n");
   fflush(log_file);   

    while (1) {   
 
    int client_fd;
    client_fd = accept(server_fd, NULL, NULL);

    if (player_count >= 5) {
    printf("Maximum 5 players reached. Connection denied.\n");
    fprintf(log_file, "Connection denied: Maximum 5 players reached\n");
    fflush(log_file);
    close(client_fd);
    continue;
    }

    if (client_fd < 0) {
     perror("accept");
     return 1;
    }
   player_count++;
  
   struct Player player;

   player.player_id = player_count;
   player.game_points = 0;
   player.client_fd = client_fd;
   player.status = WAITING;
  
   int bytes_received;
   bytes_received = recv(client_fd, player.player_name,
   sizeof(player.player_name) - 1, 0);
   
    
   if (bytes_received < 0) {
    perror("recv");
    return 1;
   }
   player.player_name[bytes_received] = '\0';
   players[player_count - 1] = player;

   struct ClientInfo *client_info = malloc(sizeof(struct ClientInfo));

   client_info->client_fd = client_fd;
   client_info->player_id = player.player_id;

  
   pthread_t thread_id;
   pthread_create(&thread_id, NULL, handle_client, client_info);
   pthread_detach(thread_id);

   if (player_count >= 3) {
    printf("Minimum 3 players reached. Game can start.\n");
   }

   printf("Stored Player ID: %d\n", players[player_count - 1].player_id);
   fprintf(log_file, "Player connected: ID=%d, Name=%s\n",
        player.player_id, player.player_name);
   fflush(log_file);
   printf("Stored Player Name: %s\n", players[player_count - 1].player_name);
   printf("Stored Points: %d\n", players[player_count - 1].game_points);
   
   printf("Player ID: %d\n", player.player_id);  
   printf("Player Name: %s\n", player.player_name);
   printf("Game Points: %d\n", player.game_points);

   }  
    return 0;
}

