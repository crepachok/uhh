#include <csignal>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int pid_c = 0;

void handle_term(int signal){
    printf("Graceful exit pid: %d...\n", getpid());

    exit(0);
}

void handle_termp(int signal){
    kill(pid_c, SIGTERM);
    wait(NULL);
    
    printf("Graceful exit pid: %d\n", getpid());
    
    exit(0);
}

void handle_sigchld(int signal){
    printf("Child changed state. Sig: %d\n", signal);
}

int main(){
    signal(SIGINT, handle_term);
    
    pid_c = fork();
    if (pid_c == 0){
        printf("Child process pid: %d\n", getpid());
    }
    else {
        printf("Parent process pid: %d\n", getpid());

        signal(SIGTERM, handle_termp);

        struct sigaction sa{};

        sa.sa_handler = handle_sigchld;
        sa.sa_flags = 0;
        sigemptyset(&sa.sa_mask);

        sigaction(SIGCHLD, &sa, NULL);
    }

    pause();
}