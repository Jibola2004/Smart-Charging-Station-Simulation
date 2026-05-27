

#ifndef TASK1_PARKING_QUEUE_H
#define TASK1_PARKING_QUEUE_H
#include <semaphore.h>
#include <pthread.h>



typedef struct {
    int id;
    char type;  // E for Emergency and N for normal
    int priority; // lower number == higher priority
    int charge_time; // track the charge duration of each car

} Vehicle;

typedef struct {
    Vehicle *cars;
    int size; // current number of car in the queue
    int car_capacity; // max number of car that can be in the queue
    int busy_port;  // if port is busy 1 otherwise 0
} ParkingQueue;

// shared resources
extern ParkingQueue station;
extern pthread_mutex_t mutex;
extern sem_t vehicle_ready;


// prototype Functions for Parking_Queue.c
void initQueue(ParkingQueue* pq, int capacity);
int isFull(ParkingQueue* pq); // check if the queue is empty
int isEmpty(ParkingQueue* pq); // check if the queue is full
int enqueue(ParkingQueue* pq, int id, char type); // add a new queue and arrange according to the priority.
Vehicle dequeue(ParkingQueue* pq); // remove vehicle from the queue and display it.
void freeQueue(ParkingQueue* pq); // free the allocated space for vehicle cars.
void printQueueState(ParkingQueue* pq, int charging_id);


#endif //TASK1_PARKING_QUEUE_H


