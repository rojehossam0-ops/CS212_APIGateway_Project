#ifndef STACK_H
#define STACK_H

#include "Models.h"

struct StackNode {
    ApiRequest req;
    StackNode* next;

    StackNode(ApiRequest r) {
        req = r;
        next = nullptr;
    }
};

class FailedStack {
private:
    StackNode* top;
    int count;

public:
    FailedStack();
    ~FailedStack();

    bool isEmpty();
    int size();
    void push(ApiRequest r);
    bool pop(ApiRequest& outReq);
    bool peek(ApiRequest& outReq);
    void clear();
    void display();
};

#endif