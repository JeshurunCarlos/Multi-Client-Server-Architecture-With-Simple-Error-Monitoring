#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<time.h>
#include"socket.h>

// This Program Should Have A Monitor Task, Data Receive Task, Temp Analysis & Rot_Analysis Tasks
int main(int argc, const char* argv[]){
    int socketFD = socket(AF_INET, SOCK_STREAM, 0);

    
    
    
    
    
    
    return 0;
}


void temp_analysis(){

    if (thrusters.rand_data > 220 || < -60 || > 50){
        printf("Rocket Is On Fire");
    }




}

void rot_analysis(){

    if (thrusters.rand_data > 16 || < -60 || > 50){
            printf("Spinning Is Out Of Control");
        }



}
