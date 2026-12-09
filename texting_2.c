#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/ip.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

#define IP "192.168.1.75"
#define MY_PORT 1235
#define PEER_PORT 1234
#define BUFLEN 256

char line[BUFLEN];
struct sockaddr_in server_addr, client_addr, peer_addr;
int mysock, r, len, n;
pthread_t thread1, thread2;

void udp_connection_init();
void *send_message(void* arg);
void *recieve_message(void *arg);

int main(void){
    udp_connection_init();

    printf("Welcome to Leptich messaging\n");
    printf("you are on port %d talking to port %d to exit type /quit\n",MY_PORT, PEER_PORT);
    
    if(pthread_create(&thread1, NULL,send_message,NULL) != 0){
        printf("thread1 creation error terminating contact\n");
        exit(1);
    }

    if(pthread_create(&thread2, NULL,recieve_message, NULL) != 0){
        printf("Thread2 creation error terminating contact\n");
        exit(1);
    }

    pthread_join(thread1,NULL);

    close(mysock);
    printf("Thank you for using leptich messaging\n");
    return 0;
}


void udp_connection_init(){
  printf("create datagram socket\n");
  mysock = socket(AF_INET, SOCK_DGRAM, 0);   //SO_REUSEPORT
  if (mysock < 0)
  {
    printf("socket call failed\n");
    exit(1);
  }
  printf("fill server address with host IP and Port number\n");
  server_addr.sin_family = AF_INET;
  memset(&server_addr,0,sizeof(server_addr));
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  server_addr.sin_port = htons(MY_PORT);
  printf("bind the socket");
  r = bind(mysock, (struct sockaddr*)&server_addr, sizeof(server_addr));
  if (r<0)
  {
    printf("bind failed\n");
    exit(1);
  }
  printf("Filling peer address with peer IP and Port number\n");
  memset(&peer_addr,0,sizeof(peer_addr));
  peer_addr.sin_family = AF_INET;
  peer_addr.sin_port = htons(PEER_PORT);
  r = inet_pton(AF_INET, IP, &peer_addr.sin_addr);
  if(r != 1){
    printf("Bad peer IP\n");
    exit(1);
  }

  printf("udp setup done\n");
}

void *send_message(void* arg){
    while(fgets(line, BUFLEN, stdin) != NULL){
        line[strlen(line)-1] = 0;
        if(!strcmp(line,"quit")){
            break;
        }

        if (line[0] == 0){
            continue;
        }

        r = sendto(mysock, line,strlen(line),0,(struct sockaddr*)&peer_addr, sizeof(peer_addr));
        if(r < 0){
            printf("sending message error\n");
        }


    }
    return NULL;
}

void *recieve_message(void *arg){
    char recieve[BUFLEN];

    while(1){
        len = sizeof(client_addr);
        n = recvfrom(mysock, recieve, BUFLEN-1, 0, (struct sockaddr*)&client_addr, &len);
        if(n < 0){
            printf("reciving error\n");
            continue;
        }
        recieve[n] = 0;

        printf("[%s:%d] %s\n", inet_ntoa(client_addr.sin_addr),ntohs(client_addr.sin_port), recieve);
        fflush(stdout);
    }
    return NULL;
}