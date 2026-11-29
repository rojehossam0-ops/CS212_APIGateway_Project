#include "Stack.h"
#include <iostream>

using namespace std;

FailedStack::FailedStack() {
    top = nullptr;
    count = 0;
}

FailedStack::~FailedStack() {
    clear();
}

bool FailedStack::isEmpty() {
    return top == nullptr;
}

int FailedStack::size() {
    return count;
}

void FailedStack::push(ApiRequest r) {
    StackNode* temp = new StackNode(r);
    temp->next = top;
    top = temp;
    count++;
}

bool FailedStack::pop(ApiRequest& outReq) {
    if (isEmpty()) {
        return false;
    }
    StackNode* temp = top;
    outReq = top->req;
    top = top->next;
    delete temp;
    count--;
    return true;
}

bool FailedStack::peek(ApiRequest& outReq) {
    if (isEmpty()) {
        return false;
    }
    outReq = top->req;
    return true;
}

void FailedStack::clear() {
    while (!isEmpty()) {
        StackNode* temp = top;
        top = top->next;
        delete temp;
    }
    count = 0;
}

void FailedStack::display() {
    if (isEmpty()) {
        cout << "Failed stack is empty.\n";
        return;
    }
    cout << "\n--- Failed Requests Stack (Top to Bottom) ---\n";
    StackNode* curr = top;
    while (curr != nullptr) {
        cout << "Req ID: " << curr->req.requestId
             << " | Path: " << curr->req.endpointPath
             << " | Reason: " << curr->req.failureReason << "\n";
        curr = curr->next;
    }
}