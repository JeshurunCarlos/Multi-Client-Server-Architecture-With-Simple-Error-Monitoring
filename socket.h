#ifndef SOCKET_H
#define SOCKET_H
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<signal.h>
#include<unistd.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<time.h>
#include<errno.h>
#include<pthread.h>

#define PORT 9001

typedef struct { //Removed __attribute__((packed))
    char program_id[10];
    int pack_num;
    int rand_data;
    struct tm cur_time;
} DataPacket;

typedef struct {
    int socketFD;
    DataPacket dataload;
    char program_name[16];
} ThreadArgs;

int create_socket();
void thread_create(int socketFD, DataPacket dataload, const char *progn);
void *send_data_gs(void *arg);

uint16_t timestamp(void);

#endif

