#include <iostream>
#include <string>
using namespace std;

// ================= PATIENT STRUCTURE =================

struct Patient {
    int id;
    string name;
    int age;
    string disease;
    Patient* next;
};

// ================= LINKED LIST =================

class PatientList {
public:
    Patient* head;

    PatientList() {
        head = NULL;
    }

    bool exists(int id) {
        Patient* temp = head;
        while (temp != NULL) {
            if (temp->id == id)
                return true;
            temp = temp->next;
        }
        return false;
    }

    void addPatient(int id, string name, int age, string disease) {
        if (exists(id)) {
            cout << "Patient ID already exists!\n";
            return;
        }

        Patient* newPatient = new Patient;
        newPatient->id = id;
        newPatient->name = name;
        newPatient->age = age;
        newPatient->disease = disease;
        newPatient->next = NULL;

        if (head == NULL) {
            head = newPatient;
        }
        else {
            Patient* temp = head;
            while (temp->next != NULL) {
                temp = temp->next;
            }
            temp->next = newPatient;
        }

        cout << "Patient added successfully!\n";
    }

    void displayPatients() {
        if (head == NULL) {
            cout << "No patients available.\n";
            return;
        }

        Patient* temp = head;
        cout << "\n===== PATIENT RECORDS =====\n";

        while (temp != NULL) {
            cout << "Patient ID: " << temp->id << endl;
            cout << "Name: " << temp->name << endl;
            cout << "Age: " << temp->age << endl;
            cout << "Disease: " << temp->disease << endl;
            cout << "-------------------------\n";
            temp = temp->next;
        }
    }

    void searchPatient(int id) {
        Patient* temp = head;

        while (temp != NULL) {
            if (temp->id == id) {
                cout << "\nPatient Found!\n";
                cout << "ID: " << temp->id << endl;
                cout << "Name: " << temp->name << endl;
                cout << "Age: " << temp->age << endl;
                cout << "Disease: " << temp->disease << endl;
                return;
            }
            temp = temp->next;
        }

        cout << "Patient not found.\n";
    }

    void deletePatient(int id) {
        if (head == NULL) {
            cout << "No patient records available.\n";
            return;
        }

        if (head->id == id) {
            Patient* temp = head;
            head = head->next;
            delete temp;
            cout << "Patient deleted successfully!\n";
            return;
        }

        Patient* current = head;

        while (current->next != NULL && current->next->id != id) {
            current = current->next;
        }

        if (current->next == NULL) {
            cout << "Patient not found.\n";
        }
        else {
            Patient* temp = current->next;
            current->next = temp->next;
            delete temp;
            cout << "Patient deleted successfully!\n";
        }
    }

    void sortPatients() {
        if (head == NULL || head->next == NULL) {
            cout << "Not enough patients to sort.\n";
            return;
        }

        Patient* i;
        Patient* j;

        for (i = head; i->next != NULL; i = i->next) {
            for (j = head; j->next != NULL; j = j->next) {
                if (j->age > j->next->age) {

                    int tempID = j->id;
                    string tempName = j->name;
                    int tempAge = j->age;
                    string tempDisease = j->disease;

                    j->id = j->next->id;
                    j->name = j->next->name;
                    j->age = j->next->age;
                    j->disease = j->next->disease;

                    j->next->id = tempID;
                    j->next->name = tempName;
                    j->next->age = tempAge;
                    j->next->disease = tempDisease;
                }
            }
        }

        cout << "Patients sorted by age successfully!\n";
    }

    ~PatientList() {
        Patient* temp;
        while (head != NULL) {
            temp = head;
            head = head->next;
            delete temp;
        }
        }
};
