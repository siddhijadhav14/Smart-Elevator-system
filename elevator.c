#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/msg.h>
#include <sys/shm.h>
#include <pthread.h>
#include <fcntl.h>
#include <string.h>
#include "libraries.h"

int msgid, shmid;
struct shared_data *data;
pthread_mutex_t lock;

void *movement_thread(void *arg)
{
    int last_target = -1;

    while (1) 
    {
        pthread_mutex_lock(&lock);

        if (data->front < data->rear) 
        {
            int target = data->queue[data->front];

            // ✅ Print only when target changes
            if (target != last_target)
            {
                printf("\nNew target floor: %d\n", target);

                // Check if it's pickup or drop
                if (data->front % 2 == 0)
                    printf("Going to SOURCE (pickup)\n");
                else
                    printf("Going to DESTINATION (drop)\n");

                last_target = target;
            }

            if (data->current_floor < target) 
            {
                data->current_floor++;
                data->direction = 1;
            } 
            else if (data->current_floor > target) 
            {
                data->current_floor--;
                data->direction = -1;
            } 
            else 
            {
                printf("Reached floor %d\n", target);

                printf("Door opening...\n");
                sleep(1);
                printf("Door closing...\n");

                data->front++;
                last_target = -1; // reset for next request
            }

            printf("Current floor: %d\n", data->current_floor);
        }

        pthread_mutex_unlock(&lock);
        sleep(1);
    }
}


// 📝 LOGGER (unchanged)
void *logger_thread(void *arg) 
{
    int fd = open("elevator.log", O_CREAT | O_WRONLY | O_APPEND, 0644);
    char buffer[100];

    while (1) 
    {
        pthread_mutex_lock(&lock);
        sprintf(buffer, "Floor: %d Direction: %d\n",
                data->current_floor, data->direction);
        pthread_mutex_unlock(&lock);

        write(fd, buffer, strlen(buffer));
        sleep(2);
    }

    close(fd);
}

int main() 
{
    msgid = msgget(1234, 0666 | IPC_CREAT);
    shmid = shmget(5678, sizeof(struct shared_data), 0666 | IPC_CREAT);

    data = (struct shared_data *)shmat(shmid, NULL, 0);

    // INIT
    data->current_floor = 0;
    data->direction = 0;
    data->front = 0;
    data->rear = 0;

    pthread_mutex_init(&lock, NULL);

    pthread_t t1, t2;

    pthread_create(&t1, NULL, movement_thread, NULL);
    pthread_create(&t2, NULL, logger_thread, NULL);

    struct request req;

    while (1) 
    {
        msgrcv(msgid, &req, sizeof(req) - sizeof(long), 1, 0);

        pthread_mutex_lock(&lock);

        printf("\nReceived request: %d -> %d\n", req.source, req.destination);

        // Add source then destination
        if (data->rear < MAX_REQUESTS - 2) 
        {
            data->queue[data->rear++] = req.source;
            data->queue[data->rear++] = req.destination;
        } 
        else
        {
            printf("Queue full!\n");
        }

        pthread_mutex_unlock(&lock);
    }

    return 0;
}
