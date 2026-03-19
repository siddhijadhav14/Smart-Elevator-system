#ifndef COMMON_H
#define COMMON_H

#define MAX_REQUESTS 50
#define MAX_FLOORS 6   // floors 0 to 5

struct request 
{
    long mtype;
    int source;
    int destination;
};

struct shared_data 
{
    int current_floor;
    int direction;

    int queue[MAX_REQUESTS];
    int front;
    int rear;
};

#endif
