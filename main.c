#include <stdio.h>
#include"Parking_Queue.h"
#include <time.h>
#include <unistd.h>
#include <stdlib.h>
# define TRUE 1

// NAME: FATHIU AJIBOLA ODETOLA
// STUDENT ID: 2735249




ParkingQueue station;
pthread_mutex_t mutex;
sem_t vehicle_ready;


void* charger_thread(void* arg){
    /*
     *create an infinite loop, so that the charging thread keeps waiting for available car
     * when a vehicle becomes available,
     * it waits on the semaphores,
     * it locks the resources shared using mutex
     * dequeue a car from the parking queue
     * signal that the charging port is busy
     * print the queue current state
     * unlock the mutex
     * the thread simulate charging by sleeping for the duration of the charging time
     * after the charging is done, the thread lock the mutex again and signal the charging port
     * is free
     * print finalization message
     * unlock the mutex
     * */
    while(TRUE){
        sem_wait(&vehicle_ready);
        pthread_mutex_lock(&mutex);
        Vehicle car = dequeue(&station);
        station.busy_port = 1;
        printQueueState(&station, car.id);
        pthread_mutex_unlock(&mutex);
        // ( 1 unit = 10ms)
        usleep(car.charge_time * 10000);
        pthread_mutex_lock(&mutex);
        station.busy_port = 0;
        printf("[PORT] Finished charging car with ID: %d. Port is now free.\n", car.id);
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}


void* vehicle_thread(void* arg) {
    /*
     * create vehicle pointer
     * lock the resource using mutex
     * check if the parking queue is not full,
     * if true:
     * enqueue a new vehicle into the parking queue
     * unlock the resources using mutex
     * signal from the semaphore that a resource is available
     *
     * if false:
     * print that the queue is full
     * unlock the resources using mutex
     *
     * free memory allocated to vehicle
     * return null
     * */
    Vehicle* v = (Vehicle *) arg;

    pthread_mutex_lock(&mutex);
    if (!isFull(&station)) {
        enqueue(&station, v->id, v->type);
        station.cars[station.size - 1].charge_time = v->charge_time;
        pthread_mutex_unlock(&mutex);
        sem_post(&vehicle_ready);
    }
    else {
        printf("Vehicle %d (%c) left. (Queue full)\n", v->id, v->type);
        pthread_mutex_unlock(&mutex);
    }

    free(v);
    return NULL;
}


int main() {


    srand(time(NULL));

    pthread_t charger;
    pthread_mutex_init(&mutex, NULL);
    sem_init(&vehicle_ready, 0, 0);




    int random_capacity = (rand() % 5) + 1;
    initQueue(&station, random_capacity);
    printf("[SYSTEM] Station initialized with %d waiting slots.\n", random_capacity);

    pthread_create(&charger, NULL, charger_thread, NULL);


    int total_vehicles = (rand() % 9) + 2;
    printf("[SYSTEM] Simulation will process %d total vehicles today.\n\n", total_vehicles);

    for (int i = 0; i < total_vehicles; i++) {
        Vehicle* v = (Vehicle*)malloc(sizeof(Vehicle));
        if (v == NULL) continue;

        pthread_t v_tid;
        v->id = i + 1;
        v->type = (rand() % 2 == 0) ? 'N' : 'E';


        v->charge_time = (rand() % 200) + 1;

        pthread_create(&v_tid, NULL, vehicle_thread, v);
        pthread_detach(v_tid);


        int random_arrival_delay = (rand() % 900000) + 100000;
        usleep(random_arrival_delay);
    }


    pthread_join(charger, NULL);




    freeQueue(&station);
    pthread_mutex_destroy(&mutex);
    sem_destroy(&vehicle_ready);
    return 0;
}