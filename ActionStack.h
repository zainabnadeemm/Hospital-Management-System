#ifndef ACTION_STACK_H
#define ACTION_STACK_H

#include <string>

class ActionStack {
private:
    std::string actions[100];
    int top;

public:
    ActionStack();

    void push(const std::string& action);
    void pop();
    void peek() const;
    void display() const;
};

#endif
