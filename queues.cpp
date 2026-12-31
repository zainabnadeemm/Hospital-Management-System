#include "queues.h"

WaitingQueue::WaitingQueue() {
    front = 0;
    rear = -1;
}

void WaitingQueue::enqueue(int id) {
    if (rear == 99) {
        cout << "Waiting queue is full.\n";
        return;
    }
    arr[++rear] = id;
    cout << "Patient added to waiting queue.\n";
}

void WaitingQueue::dequeue() {
    if (front > rear) {
        cout << "Waiting queue is empty.\n";
        return;
    }
    cout << "Patient " << arr[front] << " is being served.\n";
    front++;
}

void WaitingQueue::display() {
    if (front > rear) {
        cout << "Waiting queue is empty.\n";
        return;
    }
    cout << "Waiting Patient IDs: ";
    for (int i = front; i <= rear; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

EmergencyQueue::EmergencyQueue() {
    count = 0;
}

void EmergencyQueue::addEmergency(int id, int level) {
    if (count == 100) {
        cout << "Emergency queue is full.\n";
        return;
    }
    int i = count - 1;
    while (i >= 0 && severity[i] < level) {
        ids[i + 1] = ids[i];
        severity[i + 1] = severity[i];
        i--;
    }
    ids[i + 1] = id;
    severity[i + 1] = level;
    count++;
    cout << "Emergency patient added successfully!\n";
}

void EmergencyQueue::serveEmergency() {
    if (count == 0) {
        cout << "No emergency patients.\n";
        return;
    }
    cout << "Emergency patient served: " << ids[0] << endl;
    for (int i = 0; i < count - 1; i++) {
        ids[i] = ids[i + 1];
        severity[i] = severity[i + 1];
    }
    count--;
}

void EmergencyQueue::display() {
    if (count == 0) {
        cout << "No emergency patients.\n";
        return;
    }
    cout << "\n===== EMERGENCY PATIENTS =====\n";
    for (int i = 0; i < count; i++) {
        cout << "Patient ID: " << ids[i]
             << " Severity: " << severity[i] << endl;
    }
}
