#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<time.h>
#include"socket.h"

// time_t timestamp = time(NULL);
// struct tm *cur_time = localtime(&timestamp);
// printf("%02d:%02d:%02d\n", cur_time->tm_hour, cur_time->tm_min, cur_time->tm_sec);
// sleep(1);

//Random Number Generator
int rand_generate(){
    //Generate A Random Number Between -100 & 100
    int upper_limit = 100;
    int lower_limit = 0;
    srand(time(NULL));
    
    int rand_val = ((rand() % (((upper_limit - lower_limit + 1) + lower_limit))) - 100);
    return rand_val;
}

int main(int argc, char const *argv[]){
    int thrustFD = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in servAddr;
    memset(&servAddr, 0, sizeof(servAddr));
    servAddr.sin_family = AF_INET;
    servAddr.sin_port = htons(PORT);
    // servAddr.sin_addr.s_addr = INADDR_ANY; 
    inet_pton(AF_INET, "127.0.0.1", &servAddr.sin_addr);

    int connectStatus = connect(thrustFD, (struct sockaddr*)&servAddr,sizeof(servAddr));
    
    if (connectStatus == -1) {
        perror ("Ground Station (Server) Is Not Active. Execute Ground Station First");
        return 1;
    }
    srand(time(NULL));
    // Loop To Send Data To The Server
    while(1){
        //Ensure DataPack Has The Time, Random Data, .. Ready To Transmit To The GroundStation (Server.c)
        static int packet_count = 0;
        DataPacket thrusters;
        memset(&thrusters, 0, sizeof(thrusters));
        strncpy(thrusters.program_id, "TPTH02", sizeof(thrusters.program_id) -1);
        thrusters.program_id[sizeof(thrusters.program_id) -1] = '\0';
        thrusters.pack_num = ++packet_count;
        time_t timestamp = time(NULL);
        thrusters.cur_time = *localtime(&timestamp);
        printf("\n%02d:%02d:%02d ", thrusters.cur_time.tm_hour, thrusters.cur_time.tm_min, thrusters.cur_time.tm_sec);
        
        printf("Data: ");
        printf("%d\n", rand_generate());
        thrusters.rand_data = rand_generate();

        int bytes_sent = send(thrustFD, (void *)&thrusters, sizeof(thrusters), 0);
        if (bytes_sent == -1){
            perror("Temp_Th_Data Send Failed\n");
            break;
        }
        else {
            printf("Temp_Th Data Sent To GS (Server)\n");
        }
        sleep(1);
    }
    close(thrustFD);
    return 0;
}