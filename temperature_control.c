#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<time.h>
#include"socket.h"


int rand_generate(){
    int16_t upper_limit = 100;
    int16_t lower_limit = -100;
    srand(time(NULL));
    int rand_val = rand() % (((upper_limit - lower_limit + 1) + lower_limit));
    return rand_val;
}

int main(int argc, char const *argv[]){
    int tempconFD = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in tcServAddr;
    memset(&tcServAddr, 0, sizeof(tcServAddr));
    tcServAddr.sin_family = AF_INET;
    tcServAddr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &tcServAddr.sin_addr);

    int connectStatus = connect(tempconFD, (struct sockaddr*)&tcServAddr,sizeof(tcServAddr));
    if (connectStatus == -1) {
        perror ("Ground Station Not Live. Execute Ground Station First\n");
        return 1;
    }
    srand(time(NULL));

    while(1){
        static int packet_count = 0;
        DataPacket payload;
        memset(&payload, 0, sizeof(payload));
        strncpy(payload.program_id, "TPCT01" , sizeof(payload.program_id) - 1);
        payload.program_id[sizeof(payload.program_id) - 1] = '\0';
        payload.pack_num = ++packet_count;
        time_t timestamp = time(NULL);
        payload.cur_time = *localtime(&timestamp);
        printf("\n%02d:%02d:%02d ", payload.cur_time.tm_hour, payload.cur_time.tm_min, payload.cur_time.tm_sec);

        printf("Data: ");
        printf("%d\n", rand_generate());
        payload.rand_data = rand_generate();

        int bytes_sent = send(tempconFD, (void *)&payload, sizeof(payload), 0);
        if (bytes_sent == -1){
            perror("Temp_Con Packet Not Delivered\n");
            break;
        }
        else {
            printf("Temp_Con Delivered To GS\n");
        }
        sleep(1);
    }
    close(tempconFD);
    printf("Temperature Control Client Killed");
    return 0;
}