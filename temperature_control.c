#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<time.h>
#include"socket.h"
#include<pthread.h>

int rand_generate(void);
void thread_create(int socketFD, DataPacket dataload, const char *progn);
void *send_data_gs(void *arg);

int rand_generate(void) {
    static int seeded = 0;
    int upper_limit = 100;
    int lower_limit = -100;

    if (!seeded) {
        srand((unsigned)time(NULL));
        seeded = 1;
    }

    return lower_limit + rand() % (upper_limit - lower_limit + 1);
}

int main(int argc, char const *argv[]){
    (void)argc;
    (void)argv;
    int tempconFD = create_socket();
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
        char clientn[] = "Temp Con";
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
        thread_create(tempconFD, payload, clientn);
        sleep(1);
    }
    printf("Temperature Control Client Stopped");
    return 0;
}