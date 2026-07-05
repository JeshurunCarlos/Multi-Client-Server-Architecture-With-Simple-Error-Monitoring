#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<signal.h>
#include<unistd.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<time.h>
#include"socket.h"

#define TRUE 1
#define FALSE 0

volatile sig_atomic_t running  = 1;

void handle_sigint(int sign){
    (void)sign;
    running = 0;
}

static int receive_packet(int clientsocket, DataPacket *datap){
    int receive_bytes = 0;
    int expect_bytes = sizeof(*datap);
    char *buffer = (char *)datap;

    while (receive_bytes < expect_bytes) {
        int data = recv(clientsocket, buffer + receive_bytes, expect_bytes - receive_bytes, 0);
        if (data <= 0) {
            return data;
        }
        receive_bytes += data;
    }
    return receive_bytes;
}

void error_monitor(const char *error_mes){
    const char *errors[] = {"ROF", "ROUC", "NP"};

    if (strcmp(error_mes, errors[0]) == 0){
        printf("Rocket Is On Fire\n");
    }else if (strcmp(error_mes, errors[1]) == 0){
        printf("Spinning Out Of Control\n");

    }else if (strcmp(error_mes, errors[2]) == 0){
        printf("System Functioning Optimally\n");
    }else{
        printf("Invalid Error Code\n");
    }
}

void rot_analysis(int spin1, int spin2){
    const char *mess_list[] = {"ROUC", "NP"};
    static int data_count = 0;
    static int data_arr[3] = {0};

    int index = data_count % 3;
    data_arr[index] = spin1;
    data_count++;

    if (data_count >= 3){
        int condt = (data_arr[0] > 90) && (data_arr[1] > 90) && (data_arr[2] > 90);
        if (spin2 > 16){
            if (condt == 1){
                error_monitor(mess_list[0]);
            } else {

            }
        } else if (spin2 <= 16 && !condt){
             error_monitor(mess_list[1]);
        }
        data_count = 0;
        memset(data_arr, 0, sizeof(data_arr));
    }
}

void temp_analysis(int temp1, int temp2){
    const char *mess_list[] = {"ROF", "NP"};
    if (temp1 > 16 || (temp2 < -60 || temp2 > 50)){
        error_monitor(mess_list[0]);
    } else {
        error_monitor(mess_list[1]);
    }
}

int main(int argc, char const *argv[]) {
    struct sockaddr_in gsAddr;
    gsAddr.sin_family = AF_INET;
    gsAddr.sin_port = htons(PORT);
    gsAddr.sin_addr.s_addr = INADDR_ANY;
    int master_soc, mul_soc, bind_soc, listen_soc;
    int cli = TRUE;
    const char *program_id[4] = {"TPCT01", "TPTH02", "ACCR03", "GYRK04"};

    master_soc = socket(AF_INET, SOCK_STREAM, 0);
    mul_soc = setsockopt(master_soc, SOL_SOCKET, SO_REUSEADDR, (char *)&cli, sizeof(cli));
    bind_soc = bind(master_soc, (struct sockaddr*)&gsAddr, sizeof(gsAddr));
    listen_soc = listen(master_soc, 4);

    if (master_soc < 0) {
        perror("\nSocket Failed");
        exit(EXIT_FAILURE);
    }

    if (mul_soc < 0) {
        perror("\nSetting Socket Options");
        exit(EXIT_FAILURE);
    }

    if (bind_soc < 0) {
        perror("\nBinding To Socket Address And Port Failed");
        exit(EXIT_FAILURE);
    }

    if (listen_soc < 0) {
        perror("\nListen");
        exit(EXIT_FAILURE);
    }

    printf("Ground Station Ready To Receive.....\n");

    // signal(SIGINT, handle_sigint);

    int program_sockets[4] = {0};
    int connected_programs = 0;
    int program_num = -1;

    while (connected_programs < 4) {
        int clientsocket = accept(master_soc, NULL, NULL);
        if (clientsocket < 0) {
            perror("accept");
            continue;
        }

        DataPacket packet;
        int packet_status = receive_packet(clientsocket, &packet);
        if (packet_status <= 0) {
            perror("Receive Failed");
            close(clientsocket);
            continue;
        }

        program_num = -1;
        for (int i = 0; i < 4; ++i) {
            if (strcmp(packet.program_id, program_id[i]) == 0) {
                program_num = i;
                break;
            }
        }

        if (program_num < 0 || program_sockets[program_num] != 0) {
            close(clientsocket);
            continue;
        }

        program_sockets[program_num] = clientsocket;
        connected_programs++;
        printf("Connected to %s\n", packet.program_id);
    }
    while(running){
        DataPacket datap[4];
        memset(datap, 0, sizeof(datap));

        for (int i = 0; i < 4; ++i) {
            int status = receive_packet(program_sockets[i], &datap[i]);
            if (status <= 0) {
                perror("No Active Clients / Receive Failed");
                // goto shutdown;
            }
        }

        temp_analysis(datap[0].rand_data, datap[1].rand_data);
        rot_analysis(datap[2].rand_data, datap[3].rand_data);

        for (int i = 0; i < 4; ++i) {
            printf("%02d:%02d:%02d -> ProgramID: %s | Packet Number: %d | Random Data: %d\n",
                datap[i].cur_time.tm_hour, datap[i].cur_time.tm_min, datap[i].cur_time.tm_sec,
                datap[i].program_id, datap[i].pack_num, datap[i].rand_data);
        }
        printf("\n");
        sleep(1);
    }
// shutdown:
//     for (int i = 0; i < 4; ++i) {
//         if (program_sockets[i] != 0) {
//             close(program_sockets[i]);
//         }
//     }
    close(master_soc);
    return 0;
}