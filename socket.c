#include"socket.h"

int create_socket(){
    return socket(AF_INET, SOCK_STREAM, 0);
}

void thread_create(int socketFD, DataPacket dataload, const char *progn){
    pthread_t cli_thr;
    ThreadArgs *args = malloc(sizeof(*args));
    if (!args){
        perror("Error In Allocating Memory For Thread Function Arguments");
        return;
    }
    args->socketFD = socketFD;
    args->dataload = dataload;
    strncpy(args->program_name, progn ? progn : "Unknown", sizeof(args->program_name) - 1);
    args->program_name[sizeof(args->program_name) - 1] = '\0';

    if (pthread_create(&cli_thr, NULL, send_data_gs, args) != 0){
        perror("Thread Creation Failed");
        free(args);
        return;
    }
    pthread_detach(cli_thr);
}

void *send_data_gs(void *arg){
    ThreadArgs *args = (ThreadArgs *) arg;
    int bytes_sent = send(args->socketFD, (const void *)&args->dataload, sizeof(args->dataload), 0);
    if (bytes_sent == -1){
        fprintf(stderr, "%s Packet Not Delivered: %s\n", args->program_name, strerror(errno));
    } else {
        printf("Temp_Thrust Delivered To GS\n");
    }
    close(args->socketFD);
    free(args);
    return NULL;
}