#include <iostream>
#include "ActionStack.h"
using namespace std;

ActionStack::ActionStack() {
    top = -1;
}

void ActionStack::push(const string& action) {
    if (top == 99) {
        cout << "Action stack is full.\n";
        return;
    }

    actions[++top] = action;
    cout << "Action recorded successfully.\n";
}

void ActionStack::pop() {
    if (top == -1) {
        cout << "No recent actions available.\n";
        return;
    }

    cout << "Last action: " << actions[top] << endl;
    top--;
}

void ActionStack::peek() const {
    if (top == -1) {
        cout << "No recent actions available.\n";
        return;
    }

    cout << "Latest Action: " << actions[top] << endl;
}

void ActionStack::display() const {
    if (top == -1) {
        cout << "No actions recorded.\n";
        return;
    }

    cout << "\n===== RECENT ACTIONS =====\n";

    for (int i = top; i >= 0; i--) {
        cout << actions[i] << endl;
    }
}
