#include "LinkedList.h"
#include <iostream>

using namespace std;

EndpointList::EndpointList() {
    head = nullptr;
    count = 0;
}

EndpointList::~EndpointList() {
    clear();
}

bool EndpointList::isEmpty() {
    return head == nullptr;
}

int EndpointList::size() {
    return count;
}

bool EndpointList::insertFront(ServiceEndpoint item) {
    if (findById(item.endpointId) != nullptr || findByPath(item.path) != nullptr) {
        return false;
    }
    ListNode* temp = new ListNode(item);
    temp->next = head;
    head = temp;
    count++;
    return true;
}

bool EndpointList::insertBack(ServiceEndpoint item) {
    if (findById(item.endpointId) != nullptr || findByPath(item.path) != nullptr) {
        return false;
    }
    ListNode* temp = new ListNode(item);
    if (isEmpty()) {
        head = temp;
    } else {
        ListNode* curr = head;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = temp;
    }
    count++;
    return true;
}

bool EndpointList::deleteById(int id) {
    if (isEmpty()) {
        return false;
    }

    ListNode* curr = head;
    ListNode* prev = nullptr;

    while (curr != nullptr) {
        if (curr->ep.endpointId == id) {
            if (prev == nullptr) {
                head = curr->next;
            } else {
                prev->next = curr->next;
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

ServiceEndpoint* EndpointList::findById(int id) {
    ListNode* curr = head;
    while (curr != nullptr) {
        if (curr->ep.endpointId == id) {
            return &(curr->ep);
        }
        curr = curr->next;
    }
    return nullptr;
}

ServiceEndpoint* EndpointList::findByPath(string path) {
    ListNode* curr = head;
    while (curr != nullptr) {
        if (curr->ep.path == path) {
            return &(curr->ep);
        }
        curr = curr->next;
    }
    return nullptr;
}

bool EndpointList::setActive(int id, bool active) {
    ServiceEndpoint* found = findById(id);
    if (found == nullptr) {
        return false;
    }
    found->isActive = active;
    return true;
}

void EndpointList::clear() {
    while (!isEmpty()) {
        ListNode* temp = head;
        head = head->next;
        delete temp;
    }
    count = 0;
}

void EndpointList::display() {
    if (isEmpty()) {
        cout << "No endpoints found.\n";
        return;
    }
    cout << "\n--- Service Endpoints List ---\n";
    ListNode* curr = head;
    while (curr != nullptr) {
        cout << "EP ID: " << curr->ep.endpointId
             << " | Path: " << curr->ep.path
             << " | Service: " << curr->ep.targetService
             << " | Limit: " << curr->ep.rateLimit << "/min"
             << " | Status: " << (curr->ep.isActive ? "ACTIVE" : "DISABLED") << "\n";
        curr = curr->next;
    }
}