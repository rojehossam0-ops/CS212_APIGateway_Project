#ifndef QUEUE_H
#define QUEUE_H

#include "Models.h"

struct QueueNode {
    ApiRequest req;
    QueueNode* next;

    QueueNode(ApiRequest r) {
        req = r;
        next = nullptr;
    }
};

class RequestQueue {
private:
    QueueNode* front;
    QueueNode* rear;
    int count;

public:
    RequestQueue();
    ~RequestQueue();

    bool isEmpty();
    int size();
    void enqueue(ApiRequest r);
    bool dequeue(ApiRequest& outReq);
    bool getFront(ApiRequest& outReq);
    bool removeById(int id);
    void clear();
    void display();
};

#endif