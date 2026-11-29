#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "Models.h"

struct ListNode {
    ServiceEndpoint ep;
    ListNode* next;

    ListNode(ServiceEndpoint item) {
        ep = item;
        next = nullptr;
    }
};

class EndpointList {
private:
    ListNode* head;
    int count;

public:
    EndpointList();
    ~EndpointList();

    bool isEmpty();
    int size();
    bool insertFront(ServiceEndpoint item);
    bool insertBack(ServiceEndpoint item);
    bool deleteById(int id);
    ServiceEndpoint* findById(int id);
    ServiceEndpoint* findByPath(string path);
    bool setActive(int id, bool active);
    void clear();
    void display();
};

#endif