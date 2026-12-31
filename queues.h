#ifndef QUEUES_H
#define QUEUES_H

#include <iostream>
using namespace std;

class WaitingQueue {
    int arr[100];
    int front, rear;

public:
    WaitingQueue();
    void enqueue(int id);
    void dequeue();
    void display();
};

class EmergencyQueue {
    int ids[100];
    int severity[100];
    int count;

public:
    EmergencyQueue();
    void addEmergency(int id, int level);
    void serveEmergency();
    void display();
};

#endif
