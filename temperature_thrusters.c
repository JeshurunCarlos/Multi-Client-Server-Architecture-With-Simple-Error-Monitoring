#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<time.h>
#include"socket.h"

int rand_generate(void);
void thread_create(int socketFD, DataPacket dataload, const char *progn);
void *send_data_gs(void *arg);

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
        perror ("Ground Station Not Live. Execute Ground Station First\n");
        return 1;
    }
    srand(time(NULL));
    // Loop To Send Data To The Server
    while(1){
        //Ensure DataPack Has The Time, Random Data, .. Ready To Transmit To The GroundStation (Server.c)
        static int packet_count = 0;
        DataPacket thrusters;
        char clientn[] = "Temp Con";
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
        thread_create(thrustFD, thrusters, clientn);
        sleep(1);
    }
    return 0;
}