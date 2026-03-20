#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

pid_t req_pid, elev_pid;

void handle_sigint(int sig) 
{
    printf("\nShutting down system...\n");
    kill(req_pid, SIGTERM);
    kill(elev_pid, SIGTERM);
    exit(0);
}

int main() 
{
    signal(SIGINT, handle_sigint);

    printf("Controller started\n");

    req_pid = fork();
    if (req_pid == 0) 
    {
        execl("./request_generator", "request_generator", NULL);
        exit(1);
    }

    elev_pid = fork();
    if (elev_pid == 0) 
    {
        execl("./elevator", "elevator", NULL);
        exit(1);
    }

    wait(NULL);
    wait(NULL);

    printf("Controller exiting\n");
    return 0;
}
