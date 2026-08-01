#include"socket.h"

#define TRUE 1
#define FALSE 0

volatile sig_atomic_t running = 1;

typedef struct {
    int clientsocket;
} ClientThreadArgs;

void *client_handler(void *arg);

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

// void connect_error_check(struct sockaddr_in *addr, signed int backlog){
// }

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

void *client_handler(void *arg){
    ClientThreadArgs *args = (ClientThreadArgs *)arg;
    DataPacket datap;
    memset(&datap, 0, sizeof(datap));

    if (receive_packet(args->clientsocket, &datap) <= 0) {
        perror("No Active Clients / Receive Failed");
        close(args->clientsocket);
        free(args);
        return NULL;
    }

    printf("\n[Thread %lu] Received packet from client:\n", (unsigned long)pthread_self());
    printf("[Thread %lu] Program ID: %s\n", (unsigned long)pthread_self(), datap.program_id);
    printf("[Thread %lu] Packet Number: %d\n", (unsigned long)pthread_self(), datap.pack_num);
    printf("[Thread %lu] Random Data: %d\n", (unsigned long)pthread_self(), datap.rand_data);
    printf("[Thread %lu] Timestamp: %02d:%02d:%02d\n",
           (unsigned long)pthread_self(),
           datap.cur_time.tm_hour,
           datap.cur_time.tm_min,
           datap.cur_time.tm_sec);

    close(args->clientsocket);
    free(args);
    return NULL;
}

int main(int argc, char const *argv[]) {
    (void)argc;
    (void)argv;
    struct sockaddr_in gsAddr;
    gsAddr.sin_family = AF_INET;
    gsAddr.sin_port = htons(PORT);
    gsAddr.sin_addr.s_addr = INADDR_ANY;
    int cli = TRUE;

    int master_soc, mul_soc, bind_soc, listen_soc;
    master_soc = create_socket();
     if (master_soc < 0) {
        perror("\nSocket Failed");
        exit(EXIT_FAILURE);
    }
    mul_soc = setsockopt(master_soc, SOL_SOCKET, SO_REUSEADDR, (char *)&cli, sizeof(cli));
    if (mul_soc < 0) {
        perror("\nSetting Socket Options");
        exit(EXIT_FAILURE);
    }
    bind_soc = bind(master_soc, (struct sockaddr*)&gsAddr, sizeof(gsAddr));
    if (bind_soc < 0) {
        perror("\nBinding To Socket Address And Port Failed");
        exit(EXIT_FAILURE);
    }

    listen_soc = listen(master_soc, 4);
    if (listen_soc < 0) {
        perror("\nListen");
        exit(EXIT_FAILURE);
    }

    printf("Ground Station Ready To Receive.....\n");

    while (running) {
        int clientsocket = accept(master_soc, NULL, NULL);
        if (clientsocket < 0) {
            perror("No Pending Requests For Connections");
            continue;
        }

        ClientThreadArgs *args = malloc(sizeof(*args));
        if (!args) {
            perror("Error allocating thread arguments");
            close(clientsocket);
            continue;
        }

        args->clientsocket = clientsocket;

        pthread_t thread;
        if (pthread_create(&thread, NULL, client_handler, args) != 0) {
            perror("Thread Creation Failed");
            free(args);
            close(clientsocket);
            continue;
        }

        pthread_detach(thread);
    }

    return 0;
}
