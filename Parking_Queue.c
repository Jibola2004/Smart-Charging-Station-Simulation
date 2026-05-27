#include <stdio.h>
#include <stdlib.h>
#include "Parking_Queue.h"

void initQueue(ParkingQueue* pq, int capacity){
    /*Initialize the parking queue with the given capacity*/
    pq->size=0;
    pq->car_capacity = capacity;
    pq->busy_port =0;
    pq->cars = (Vehicle*)malloc(capacity * sizeof(Vehicle));
    if (pq->cars == NULL){
        printf("Vehicle Allocation for Queue Failed");
        exit(0);
    }
}

void freeQueue(ParkingQueue* pq) {
    /* Free the allocated space for cars*/
    free(pq->cars);
}

int isEmpty(ParkingQueue* pq){
    /* Check if the parking Queue is empty
     * returns 1 if true
     * returns 0 if false*/
    return pq->size == 0;
}

int isFull (ParkingQueue* pq){
    /* Check if the parking Queue is full
     * returns 1 if true
     * returns 0 if false*/
    return pq->size == pq->car_capacity;
}



void sortQueueByPriority(ParkingQueue* pq) {
    /*
     * It does nothing if the queue size is 1 or 0
     *sort by priority number, lower number equals higher priority */

    if (pq->size <= 1) {
        return;
    }

    for (int i = 1; i < pq->size; i++) {
        Vehicle key = pq->cars[i];
        int j = i - 1;

        while (j >= 0 && pq->cars[j].priority > key.priority) {
            pq->cars[j + 1] = pq->cars[j];
            j--;
        }
        pq->cars[j + 1] = key;
    }
}



int enqueue(ParkingQueue* pq, int id, char type){
    /*
     * Check if the queue is full, if true do nothing
     * if not, add the car details to the queue
     * Check if there is right type of file is entered, raise error if not.
     * Add to the end of the queue
     * Sort the queue so vehicles with type: 'E' is placed in the front of queue
     * Display The Car Status*/

    if (isFull(pq)){
        printf("The Parking Queue is Full. Car with ID:%d is to leave the Charging Station.\n", id);
        return 0;
    }


    pq->cars[pq->size].id = id;
    pq->cars[pq->size].type = type;

    if (type == 'N'){
        pq->cars[pq->size].priority = 2;
    }
    else if(type == 'E'){
        pq->cars[pq->size].priority = 1;
    }
    else {
        printf("Error: Unknown car type. Accept only (N or E)\n");
        return 0;
    }

    pq->size++;
    sortQueueByPriority(pq);

    if (type == 'E'){
        printf("Car with ID: %d and type E has been parked in the Parking Queue and sorted by Priority.\n", id);
    }
    else{
        printf("Car with ID: %d has been parked in the Parking Queue.\n", id);
    }

    return 1;
}

Vehicle dequeue(ParkingQueue*pq){
    /*
     * Check if the file is Empty. if true raise an error and return vehicle details id of -1
     * assign the removed car to a new variable,
     * rearrange the array to remove the dequeued car
     * reduce the size by 1
     * */

    if (isEmpty(pq)) {
        printf("Error: Parking Queue is empty!\n");
        Vehicle empty = {-1, ' ',-1};
        return empty;
    }
    Vehicle removed_car = pq->cars[0];
    for (int i = 0; i < pq->size - 1; i++) {
        pq->cars[i] = pq->cars[i + 1];
    }
    pq->size--;

    return removed_car;

}


void printQueueState(ParkingQueue* pq, int charging_id) {
    /*Display a uniform format for the Station Stage*/
    printf("\n=================== STATION STATUS ===================\n");
    printf("[CHARGING PORT] STATUS: BUSY | Charging Vehicle ID: %d\n", charging_id);
    printf("[PARKING QUEUE] Waiting Vehicles (%d/%d): ", pq->size, pq->car_capacity);

    if (pq->size == 0) {
        printf("EMPTY");
    } else {
        for (int i = 0; i < pq->size; i++) {
            printf("[ID: %d (%c)] ", pq->cars[i].id, pq->cars[i].type);
        }
    }
    printf("\n======================================================\n\n");
}
