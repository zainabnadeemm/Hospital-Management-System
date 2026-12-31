
// ================= STACK =================

class ActionStack {
    string actions[100];
    int top;

public:
    ActionStack() {
        top = -1;
    }

    bool isEmpty() {
        return top == -1;
    }

    bool isFull() {
        return top == 99;
    }

    void push(string action) {
        if (isFull()) {
            cout << "Action stack is full.\n";
            return;
        }

        actions[++top] = action;

        cout << "Action pushed successfully!\n";
    }

    void pop() {
        if (isEmpty()) {
            cout << "No recent actions available.\n";
            return;
        }

        cout << "Last action removed: "
             << actions[top] << endl;

        top--;
    }

    void peek() {
        if (isEmpty()) {
            cout << "Stack is empty.\n";
            return;
        }

        cout << "Top action: " << actions[top] << endl;
    }

    void display() {
        if (isEmpty()) {
            cout << "No actions recorded.\n";
            return;
        }

        cout << "\n===== RECENT ACTIONS =====\n";

        for (int i = top; i >= 0; i--) {
            cout << actions[i] << endl;
        }
    }

    void clearStack() {
        top = -1;
        cout << "Action history cleared successfully!\n";
    }
};
