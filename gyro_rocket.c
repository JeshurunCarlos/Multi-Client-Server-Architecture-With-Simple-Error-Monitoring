#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<time.h>
#include"socket.h"

int rand_generate(){
    int upper_limit = 360;
    int lower_limit = 0;
    srand(time(NULL));
    int rand_val = rand() % (((upper_limit - lower_limit + 1) + lower_limit));
    return rand_val;
}

int main(int argc, char const *argv[]){
    int gyroFD = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in gyroservAddr;
    gyroservAddr.sin_family = AF_INET;
    gyroservAddr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &gyroservAddr.sin_addr);

    int connectStatus = connect(gyroFD, (struct sockaddr*)&gyroservAddr,sizeof(gyroservAddr));
    
    if (connectStatus == -1) {
        perror ("Ground Station (Server) Is Not Active. Execute Ground Station First");
        return 1;
    }

    //Ensure DataPack Has The Time, Random Data, .. Ready To Transmit To The GroundStation (Server.c)
    srand(time(NULL));

    while(1){
        static int packet_count = 0;
        DataPacket payload;
        memset(&payload, 0, sizeof(payload));
        strncpy(payload.program_id, "GYRK04" , sizeof(payload.program_id) - 1);
        payload.program_id[sizeof(payload.program_id) - 1] = '\0';
        payload.pack_num = ++packet_count;
        time_t timestamp = time(NULL);
        payload.cur_time = *localtime(&timestamp);
        printf("\n%02d:%02d:%02d ", payload.cur_time.tm_hour, payload.cur_time.tm_min, payload.cur_time.tm_sec);

        printf("Data : ");
        printf("%d\n", rand_generate());
        payload.rand_data = rand_generate();

        int bytes_sent = send(gyroFD, (void *)&payload, sizeof(payload), 0);
        if (bytes_sent == -1){
            perror("Gyro_Data Not Delivered");
        }
        else {
            printf("Gyro_Data Delivered To GS");
        }
        sleep(1); 
    }
    printf("Server Closed Connection");
    close(gyroFD);
}