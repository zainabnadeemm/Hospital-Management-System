#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <iostream>
#include <string>
using namespace std;

// Patient Structure
struct Patient {
    int id;
    string name;
    int age;
    string disease;
    Patient* next;
};

// Patient Linked List Class
class PatientList {
private:
    Patient* head;

public:
    PatientList();

    bool exists(int id);

    void addPatient(int id, string name, int age, string disease);

    void displayPatients();

    void searchPatient(int id);

    void deletePatient(int id);

    void sortByAge();

    ~PatientList();
};

#endif
