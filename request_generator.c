#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/msg.h>
#include <time.h>
#include "libraries.h"

int main() 
{
    int msgid = msgget(1234, 0666 | IPC_CREAT);

    struct request req;
    req.mtype = 1;

    srand(time(NULL));

    while (1) 
    {
        req.source = rand() % MAX_FLOORS;
        req.destination = rand() % MAX_FLOORS;

        if (req.source == req.destination)
            continue;

        msgsnd(msgid, &req, sizeof(req) - sizeof(long), 0);

        printf("Generated request: %d -> %d\n", req.source, req.destination);

        sleep(2);
    }

    return 0;
}
