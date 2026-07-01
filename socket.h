#ifndef SOCKET_H
#define SOCKET_H
#include<time.h>

#define PORT 9001

typedef struct { //Removed __attribute__((packed))
    char program_id[10];
    int pack_num;
    int rand_data;
    struct tm cur_time;
} DataPacket;

uint16_t timestamp(void);

#endif

