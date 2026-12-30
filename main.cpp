// File: main.cpp
#include <iostream>
#include <string>
using namespace std;
// ================= PATIENT STRUCTURE =================
// One patient record; also a node of the linked list
struct Patient {
    int id;
    string name;
    int age;
    string disease;
    Patient* next;
};
// ================= LINKED LIST =================
// Stores all patient records in a singly linked list
class PatientList {
public:
    Patient* head;
    // Starts with an empty list
    PatientList() {
        head = NULL;
    }
    // Returns true if the ID is already in the list
    bool exists(int id) {
        Patient* temp = head;
        while (temp != NULL) {
            if (temp->id == id)
                return true;
            temp = temp->next;
        }
        return false;
    }
    // Adds a new patient at the end of the list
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
    // Prints every record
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
    // Linear search by patient ID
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
    // Removes a node and frees its memory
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
        while (current->next != NULL &&
               current->next->id != id) {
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
    // Bubble sort by age (swaps the data, not the nodes)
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
    // Frees all nodes
    ~PatientList() {
        Patient* temp;
        while (head != NULL) {
            temp = head;
            head = head->next;
            delete temp;
        }
    }
};
// ================= WAITING QUEUE =================
// First-in, first-out queue of patient IDs (array based)
class WaitingQueue {
    int arr[100];
    int front, rear;
public:
    // Starts with an empty queue
    WaitingQueue() {
        front = 0;
        rear = -1;
    }
    // Adds an ID at the rear
    void enqueue(int id) {
        if (rear == 99) {
            cout << "Waiting queue is full.\n";
            return;
        }
        arr[++rear] = id;
        cout << "Patient added to waiting queue.\n";
    }
    // Serves the ID at the front
    void dequeue() {
        if (front > rear) {
            cout << "Waiting queue is empty.\n";
            return;
        }
        cout << "Patient " << arr[front]
             << " is being served.\n";
        front++;
    }
    // Prints the waiting IDs
    void display() {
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
};
// ================= PRIORITY QUEUE =================
// Keeps emergency patients ordered by severity (5 = highest)
class EmergencyQueue {
    int ids[100];
    int severity[100];
    int count;
public:
    // Starts with an empty queue
    EmergencyQueue() {
        count = 0;
    }
    // Inserts in the correct position by severity
    void addEmergency(int id, int level) {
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
    // Serves the most severe case
    void serveEmergency() {
        if (count == 0) {
            cout << "No emergency patients.\n";
            return;
        }
        cout << "Emergency patient served: "
             << ids[0] << endl;
        for (int i = 0; i < count - 1; i++) {
            ids[i] = ids[i + 1];
            severity[i] = severity[i + 1];
        }
        count--;
    }
    // Prints the emergency list
    void display() {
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
};
// ================= STACK =================
// Last-in, first-out history of actions
class ActionStack {
    string actions[100];
    int top;
public:
    // Starts with an empty stack
    ActionStack() {
        top = -1;
    }
    // Records an action
    void push(string action) {
        if (top == 99) {
            cout << "Action stack is full.\n";
            return;
        }
        actions[++top] = action;
    }
    // Shows and removes the latest action
    void pop() {
        if (top == -1) {
            cout << "No recent actions available.\n";
            return;
        }
        cout << "Last action: " << actions[top] << endl;
        top--;
    }
    // Prints actions, newest first
    void display() {
        if (top == -1) {
            cout << "No actions recorded.\n";
            return;
        }
        cout << "\n===== RECENT ACTIONS =====\n";
        for (int i = top; i >= 0; i--) {
            cout << actions[i] << endl;
        }
    }
};
// ================= BST STRUCTURE =================
// One node of the tree
struct TreeNode {
    int id;
    TreeNode* left;
    TreeNode* right;
};
// ================= BINARY SEARCH TREE =================
// Holds patient IDs for searching and sorted display
class PatientBST {
public:
    TreeNode* root;
    // Starts with an empty tree
    PatientBST() {
        root = NULL;
    }
    // Recursive insert
    TreeNode* insert(TreeNode* node, int id) {
        if (node == NULL) {
            TreeNode* newNode = new TreeNode;
            newNode->id = id;
            newNode->left = NULL;
            newNode->right = NULL;
            return newNode;
        }
        if (id < node->id) {
            node->left = insert(node->left, id);
        }
        else if (id > node->id) {
            node->right = insert(node->right, id);
        }
        return node;
    }
    // Recursive search
    bool search(TreeNode* node, int id) {
        if (node == NULL)
            return false;
        if (node->id == id)
            return true;
        if (id < node->id)
            return search(node->left, id);
        return search(node->right, id);
    }
    // In-order traversal prints IDs in ascending order
    void inorder(TreeNode* node) {
        if (node != NULL) {
            inorder(node->left);
            cout << node->id << " ";
            inorder(node->right);
        }
    }
    // Smallest node of a subtree
    TreeNode* findMin(TreeNode* node) {
        while (node != NULL && node->left != NULL) {
            node = node->left;
        }
        return node;
    }
    // Recursive delete
    TreeNode* deleteNode(TreeNode* node, int id) {
        if (node == NULL)
            return NULL;
        if (id < node->id) {
            node->left = deleteNode(node->left, id);
        }
        else if (id > node->id) {
            node->right = deleteNode(node->right, id);
        }
        else {
            if (node->left == NULL) {
                TreeNode* temp = node->right;
                delete node;
                return temp;
            }
            else if (node->right == NULL) {
                TreeNode* temp = node->left;
                delete node;
                return temp;
            }
            TreeNode* temp = findMin(node->right);
            node->id = temp->id;
            node->right = deleteNode(node->right, temp->id);
        }
        return node;
    }
    // Prints all IDs in order
    void displaySorted() {
        cout << "Patient IDs in sorted order: ";
        inorder(root);
        cout << endl;
    }
    // Frees the whole tree
    void destroy(TreeNode* node) {
        if (node != NULL) {
            destroy(node->left);
            destroy(node->right);
            delete node;
        }
    }
    ~PatientBST() {
        destroy(root);
    }
};
// ================= DOCTOR AND ROOM ARRAYS =================
struct Doctor {
    int id;
    string name;
    string specialization;
};
struct Room {
    int number;
    bool occupied;
};
// ================= MAIN FUNCTION =================
// Shows the menu and calls the selected module
int main() {
    PatientList patients;
    WaitingQueue waiting;
    EmergencyQueue emergency;
    ActionStack history;
    PatientBST bst;
    Doctor doctors[3] = {
        {1, "Ali", "Cardiologist"},
        {2, "Ahmed", "Neurologist"},
        {3, "Sara", "General Physician"}
    };
    Room rooms[3] = {
        {101, false},
        {102, false},
        {103, false}
    };
    int choice;
    int id, age, level;
    string name, disease;
    do {
        cout << "\n================================\n";
        cout << "   HOSPITAL MANAGEMENT SYSTEM\n";
        cout << "================================\n";
        cout << "1. Add Patient\n";
        cout << "2. Display Patients\n";
        cout << "3. Search Patient\n";
        cout << "4. Delete Patient\n";
        cout << "5. Sort Patients by Age\n";
        cout << "6. Add Patient to Waiting Queue\n";
        cout << "7. Serve Waiting Patient\n";
        cout << "8. Display Waiting Queue\n";
        cout << "9. Add Emergency Patient\n";
        cout << "10. Serve Emergency Patient\n";
        cout << "11. Display Emergency Queue\n";
        cout << "12. Show Recent Actions\n";
        cout << "13. Remove Recent Action\n";
        cout << "14. Search Patient ID in BST\n";
        cout << "15. Display Sorted Patient IDs\n";
        cout << "16. Delete Patient from System\n";
        cout << "17. Display Doctors\n";
        cout << "18. Display Rooms\n";
        cout << "0. Exit\n";
        cout << "\nEnter your choice: ";
        cin >> choice;
        switch (choice) {
        // ADD PATIENT
        case 1:
            cout << "Enter Patient ID: ";
            cin >> id;
            if (patients.exists(id)) {
                cout << "Patient ID already exists!\n";
                break;
            }
            cout << "Enter Patient Name: ";
            cin >> name;
            cout << "Enter Age: ";
            cin >> age;
            cout << "Enter Disease: ";
            cin >> disease;
            patients.addPatient(id, name, age, disease);
            bst.root = bst.insert(bst.root, id);
            waiting.enqueue(id);
            history.push("Patient Added");
            break;
        // DISPLAY PATIENTS
        case 2:
            patients.displayPatients();
            break;
        // SEARCH PATIENT
        case 3:
            cout << "Enter Patient ID: ";
            cin >> id;
            patients.searchPatient(id);
            break;
        // DELETE PATIENT
        case 4:
            cout << "Enter Patient ID to delete: ";
            cin >> id;
            if (!patients.exists(id)) {
                cout << "Patient not found.\n";
                break;
            }
            patients.deletePatient(id);
            bst.root = bst.deleteNode(bst.root, id);
            history.push("Patient Deleted");
            break;
        // SORT PATIENTS
        case 5:
            patients.sortPatients();
            break;
        // ADD TO WAITING QUEUE
        case 6:
            cout << "Enter Patient ID: ";
            cin >> id;
            if (patients.exists(id)) {
                waiting.enqueue(id);
            }
            else {
                cout << "Patient does not exist.\n";
            }
            break;
        // SERVE WAITING PATIENT
        case 7:
            waiting.dequeue();
            break;
        // DISPLAY WAITING QUEUE
        case 8:
            waiting.display();
            break;
        // ADD EMERGENCY PATIENT
        case 9:
            cout << "Enter Patient ID: ";
            cin >> id;
            if (!patients.exists(id)) {
                cout << "Patient does not exist.\n";
                break;
            }
            cout << "Enter Severity (1 to 5): ";
            cin >> level;
            if (level < 1 || level > 5) {
                cout << "Invalid severity level.\n";
                break;
            }
            emergency.addEmergency(id, level);
            history.push("Emergency Patient Added");
            break;
        // SERVE EMERGENCY PATIENT
        case 10:
            emergency.serveEmergency();
            break;
        // DISPLAY EMERGENCY QUEUE
        case 11:
            emergency.display();
            break;
        // DISPLAY STACK
        case 12:
            history.display();
            break;
        // POP STACK
        case 13:
            history.pop();
            break;
        // SEARCH IN BST
        case 14:
            cout << "Enter Patient ID: ";
            cin >> id;
            if (bst.search(bst.root, id)) {
                cout << "Patient ID found in BST.\n";
            }
            else {
                cout << "Patient ID not found.\n";
            }
            break;
        // INORDER TRAVERSAL
        case 15:
            bst.displaySorted();
            break;
        // DELETE PATIENT FROM SYSTEM
        case 16:
            cout << "Enter Patient ID to delete: ";
            cin >> id;
            if (patients.exists(id)) {
                patients.deletePatient(id);
                bst.root = bst.deleteNode(bst.root, id);
                history.push("Patient Deleted from System");
            }
            else {
                cout << "Patient not found.\n";
            }
            break;
        // DISPLAY DOCTORS
        case 17:
            cout << "\n===== DOCTOR RECORDS =====\n";
            for (int i = 0; i < 3; i++) {
                cout << "Doctor ID: " << doctors[i].id << endl;
                cout << "Name: " << doctors[i].name << endl;
                cout << "Specialization: "
                     << doctors[i].specialization << endl;
                cout << "----------------------\n";
            }
            break;
        // DISPLAY ROOMS
        case 18:
            cout << "\n===== ROOM RECORDS =====\n";
            for (int i = 0; i < 3; i++) {
                cout << "Room Number: " << rooms[i].number;
                cout << " Status: ";
                if (rooms[i].occupied) {
                    cout << "Occupied\n";
                }
                else {
                    cout << "Available\n";
                }
            }
            break;
        // EXIT
        case 0:
            cout << "Hospital Management System Closed.\n";
            break;
        default:
            cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);
    return 0;
}
