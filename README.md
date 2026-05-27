# Smart Charging Station Simulation

## Project Overview
This project simulates a smart electric vehicle charging station with synchronization constraints using C threads and semaphores. The simulation models real-world charging station behavior where vehicles arrive randomly and compete for limited charging resources.

## Author
**Fathiu Ajibola Odetola**

---

## Problem Description
The charging station operates with the following constraints:
* **1 charging port**: Only one vehicle can charge at a time.
* **N waiting slots**: A queue for waiting vehicles, where $N = 1$ to $5$.
* **Random charging time**: Each vehicle requires a random charging time between $1$ and $200$ time units.

### Vehicle Handling Rules
1. **Available Port**: If the charging port is available, the vehicle starts charging immediately.
2. **Busy Port with Waiting Slots**: If the port is busy but a waiting slot is available, the vehicle joins the queue.
3. **Full Station**: If both the port and the queue are full, the vehicle leaves the station.

---

## Features

### Priority Queue System
* **Vehicle Types**: Supports two vehicle types:
  * **N (Normal)**: Priority level 2.
  * **E (Emergency)**: Priority level 1 (higher priority).
* **Priority Handling**: Emergency vehicles are automatically moved to the front of the queue.
* **Scheduling**: Non-preemptive scheduling ensures emergency vehicles cannot interrupt currently charging vehicles.

### Random Generation Parameters
* **Waiting slots (N)**: 1 to 5 slots (randomized).
* **Number of vehicles**: 2 to 10 vehicles (randomized).
* **Charging time**: 1 to 200 time units (randomized).
* **Arrival times**: Randomized delays between vehicle arrivals.

---

## Technical Implementation

### Synchronization Mechanisms
* **Mutex**: Protects shared data structures (queue, port status).
* **Semaphore**: Manages vehicle readiness for charging.
* **Threads**: Each vehicle runs as a separate thread, alongside one dedicated charger thread.

### Key Components

#### Main Files
* `main.c`: Main simulation logic and thread management.
* `Parking_Queue.c`: Queue implementation with priority sorting.
* `Parking_Queue.h`: Header file with data structures and function declarations.

#### Data Structures
```c
typedef struct {
    int id;
    char type;      // 'N' for Normal, 'E' for Emergency
    int priority;   // 1 for Emergency, 2 for Normal
    int charge_time;
} Vehicle;

typedef struct {
    Vehicle* cars;
    int size;
    int car_capacity;
    int busy_port;  // 1 = busy, 0 = free
} ParkingQueue;

```

#### Functions

##### Queue Management

* `initQueue()`: Initialize queue with given capacity.
* `freeQueue()`: Free allocated memory.
* `isEmpty()`: Check if queue is empty.
* `isFull()`: Check if queue is full.
* `enqueue()`: Add vehicle to queue with priority sorting.
* `dequeue()`: Remove vehicle from front of queue.
* `sortQueueByPriority()`: Sort queue by priority (E before N).

##### Thread Functions

* `charger_thread()`: Manages charging port, processes vehicles from queue.
* `vehicle_thread()`: Represents individual vehicles arriving at station.

##### Utility Functions

* `printQueueState()`: Display current station status in formatted output.

---

## Compilation and Execution

### Prerequisites

* GCC compiler
* POSIX threads library (`pthread`)
* Linux/Unix environment (for the `usleep()` function)

### Compilation Command

```bash
gcc -o charging_station main.c Parking_Queue.c -pthread

```

### Execution

```bash
./charging_station

```

---

## Sample Output Log

```text
[SYSTEM] Station initialized with 3 waiting slots.
[SYSTEM] Simulation will process 8 total vehicles today.

Car with ID: 1 has been parked in the Parking Queue.

=================== STATION STATUS ===================
[CHARGING PORT] STATUS: BUSY | Charging Vehicle ID: 1
[PARKING QUEUE] Waiting Vehicles (0/3): EMPTY
======================================================

[PORT] Finished charging car with ID: 1. Port is now free.
Car with ID: 2 (E) has been parked in the Parking Queue and sorted by Priority.

=================== STATION STATUS ===================
[CHARGING PORT] STATUS: BUSY | Charging Vehicle ID: 2
[PARKING QUEUE] Waiting Vehicles (0/3): EMPTY
======================================================

```

---

## Simulation Flow

1. **Initialization**: Random queue capacity (1-5 slots), random total vehicles (2-10), and creates the charger thread.
2. **Vehicle Generation**: Each vehicle gets a random type (N/E), random charging time (1-200 units), and random arrival delay (0.1-0.9 seconds).
3. **Queue Management**: Emergency vehicles are prioritized at the front; normal vehicles maintain order after emergency vehicles.
4. **Charging Process**: The charger thread continuously processes the queue, simulating charging sessions using `usleep()`, and updates the port status after each charge.

---

## Technical Specifications & Details

### Time Unit Mapping

* 1 time unit = 10 milliseconds.
* Charging time = $\text{charge\_time} \times 10\text{ms}$.
* Arrival delay = Random value between 100,000 and 900,000 microseconds.

### Error Handling

* Queue full conditions.
* Invalid vehicle types.
* Memory allocation failures.
* Empty queue dequeue attempts.

### Limitations & Assumptions

* Non-preemptive scheduling (no interruption during charging).
* Fixed maximum queue capacity (cannot dynamically expand).
* Single charging port only.
* Vehicles are processed in priority order only at enqueue time.

---

## Future Improvements

* Add support for multiple charging ports.
* Implement dynamic queue resizing.
* Add statistics collection (average wait time, throughput).
* Add a configuration file for simulation parameters.
* Implement a GUI for real-time visualization.

---

## License

This project was developed as part of an academic assignment on thread synchronization and semaphore usage in C programming.

```

