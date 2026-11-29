#include "Queue.h"
#include <iostream>

using namespace std;

RequestQueue::RequestQueue() {
    front = nullptr;
    rear = nullptr;
    count = 0;
}

RequestQueue::~RequestQueue() {
    clear();
}

bool RequestQueue::isEmpty() {
    return front == nullptr;
}

int RequestQueue::size() {
    return count;
}

void RequestQueue::enqueue(ApiRequest r) {
    QueueNode* temp = new QueueNode(r);
    if (isEmpty()) {
        front = rear = temp;
    } else {
        rear->next = temp;
        rear = temp;
    }
    count++;
}

bool RequestQueue::dequeue(ApiRequest& outReq) {
    if (isEmpty()) {
        return false;
    }
    QueueNode* temp = front;
    outReq = front->req;
    front = front->next;
    if (front == nullptr) {
        rear = nullptr;
    }
    delete temp;
    count--;
    return true;
}

bool RequestQueue::getFront(ApiRequest& outReq) {
    if (isEmpty()) {
        return false;
    }
    outReq = front->req;
    return true;
}

bool RequestQueue::removeById(int id) {
    if (isEmpty()) {
        return false;
    }

    QueueNode* curr = front;
    QueueNode* prev = nullptr;

    while (curr != nullptr) {
        if (curr->req.requestId == id) {
            if (prev == nullptr) {
                front = curr->next;
                if (front == nullptr) {
                    rear = nullptr;
                }
            } else {
                prev->next = curr->next;
                if (curr == rear) {
                    rear = prev;
                }
            }
            delete curr;
            count--;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

void RequestQueue::clear() {
    while (!isEmpty()) {
        QueueNode* temp = front;
        front = front->next;
        delete temp;
    }
    rear = nullptr;
    count = 0;
}

void RequestQueue::display() {
    if (isEmpty()) {
        cout << "Request queue is empty.\n";
        return;
    }
    cout << "\n--- Incoming Request Queue (Front to Rear) ---\n";
    QueueNode* curr = front;
    while (curr != nullptr) {
        cout << "Req ID: " << curr->req.requestId
             << " | IP: " << curr->req.clientIp
             << " | " << curr->req.method << " " << curr->req.endpointPath
             << " | Priority: " << curr->req.priority << "\n";
        curr = curr->next;
    }
}