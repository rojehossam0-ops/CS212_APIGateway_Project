#include "GatewayManager.h"
#include <iostream>

using namespace std;

void GatewayManager::addEndpoint(ServiceEndpoint ep, bool toFront) {
    bool added = toFront ? endpoints.insertFront(ep) : endpoints.insertBack(ep);
    if (added) {
        cout << "Endpoint added successfully.\n";
    } else {
        cout << "Error: Duplicate endpoint ID or path.\n";
    }
}

void GatewayManager::deleteEndpoint(int id) {
    if (endpoints.deleteById(id)) {
        cout << "Endpoint deleted.\n";
    } else {
        cout << "Endpoint not found.\n";
    }
}

void GatewayManager::toggleEndpoint(int id, bool active) {
    if (endpoints.setActive(id, active)) {
        cout << "Endpoint status updated.\n";
    } else {
        cout << "Endpoint not found.\n";
    }
}

void GatewayManager::showEndpoints() {
    endpoints.display();
}

void GatewayManager::submitRequest(ApiRequest req) {
    if (indexTree.search(req.requestId) != nullptr) {
        cout << "Error: Request ID already exists.\n";
        return;
    }
    req.status = "QUEUED";
    queue.enqueue(req);
    indexTree.insert(req);
    cout << "Request " << req.requestId << " added to queue and BST.\n";
}

void GatewayManager::processNext() {
    ApiRequest req;
    if (!queue.dequeue(req)) {
        cout << "No requests in queue to process.\n";
        return;
    }

    ServiceEndpoint* ep = endpoints.findByPath(req.endpointPath);

    if (ep == nullptr) {
        req.status = "FAILED";
        req.failureReason = "404 Endpoint Not Found";
        failedStack.push(req);
        indexTree.updateStatus(req.requestId, "FAILED", req.failureReason);
        cout << "Request " << req.requestId << " FAILED (404 Not Found) -> Pushed to Stack.\n";
    } else if (!ep->isActive) {
        req.status = "FAILED";
        req.failureReason = "503 Endpoint Disabled";
        failedStack.push(req);
        indexTree.updateStatus(req.requestId, "FAILED", req.failureReason);
        cout << "Request " << req.requestId << " FAILED (503 Disabled) -> Pushed to Stack.\n";
    } else {
        req.status = "PROCESSED";
        req.failureReason = "";
        indexTree.updateStatus(req.requestId, "PROCESSED");
        cout << "Request " << req.requestId << " PROCESSED by " << ep->targetService << ".\n";
    }
}

void GatewayManager::processAll() {
    if (queue.isEmpty()) {
        cout << "Queue is empty.\n";
        return;
    }
    while (!queue.isEmpty()) {
        processNext();
    }
}

void GatewayManager::cancelRequest(int id) {
    ApiRequest* found = indexTree.search(id);
    if (found == nullptr) {
        cout << "Request not found.\n";
        return;
    }
    if (found->status != "QUEUED") {
        cout << "Only QUEUED requests can be cancelled.\n";
        return;
    }
    queue.removeById(id);
    indexTree.remove(id);
    cout << "Request " << id << " cancelled.\n";
}

void GatewayManager::searchRequest(int id) {
    ApiRequest* found = indexTree.search(id);
    if (found == nullptr) {
        cout << "Request ID " << id << " not found.\n";
        return;
    }
    cout << "\n--- Request Info ---\n"
         << "ID: " << found->requestId << "\n"
         << "IP: " << found->clientIp << "\n"
         << "Endpoint: " << found->method << " " << found->endpointPath << "\n"
         << "Priority: " << found->priority << "\n"
         << "Status: " << found->status << "\n";
    if (!found->failureReason.empty()) {
        cout << "Reason: " << found->failureReason << "\n";
    }
}

void GatewayManager::merge(ApiRequest* arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    ApiRequest* L = new ApiRequest[n1];
    ApiRequest* R = new ApiRequest[n2];

    for (int i = 0; i < n1; i++) {
        L[i] = arr[left + i];
    }
    for (int j = 0; j < n2; j++) {
        R[j] = arr[mid + 1 + j];
    }

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i].priority <= R[j].priority) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }

    while (i < n1) {
        arr[k++] = L[i++];
    }
    while (j < n2) {
        arr[k++] = R[j++];
    }

    delete[] L;
    delete[] R;
}

void GatewayManager::mergeSort(ApiRequest* arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

void GatewayManager::showSortedByPriority() {
    int n = indexTree.size();
    if (n == 0) {
        cout << "No requests to sort.\n";
        return;
    }

    ApiRequest* arr = new ApiRequest[n];
    indexTree.toArray(arr);
    mergeSort(arr, 0, n - 1);

    cout << "\n--- Requests Sorted by Priority (Merge Sort) ---\n";
    for (int i = 0; i < n; i++) {
        cout << "Priority: " << arr[i].priority
             << " | ID: " << arr[i].requestId
             << " | " << arr[i].method << " " << arr[i].endpointPath
             << " | Status: " << arr[i].status << "\n";
    }

    delete[] arr;
}

void GatewayManager::showTraversals() {
    indexTree.inorder();
    indexTree.preorder();
    indexTree.postorder();
}

void GatewayManager::peekFailed() {
    ApiRequest topReq;
    if (!failedStack.peek(topReq)) {
        cout << "No failed requests.\n";
        return;
    }
    cout << "Last Failed -> ID: " << topReq.requestId
         << " | Path: " << topReq.endpointPath
         << " | Reason: " << topReq.failureReason << "\n";
}

void GatewayManager::retryFailed() {
    ApiRequest failedReq;
    if (!failedStack.pop(failedReq)) {
        cout << "No failed requests to retry.\n";
        return;
    }
    failedReq.status = "QUEUED";
    failedReq.failureReason = "";
    queue.enqueue(failedReq);
    indexTree.updateStatus(failedReq.requestId, "QUEUED", "");
    cout << "Request " << failedReq.requestId << " moved back to queue.\n";
}

void GatewayManager::showFailed() {
    failedStack.display();
}

void GatewayManager::clearFailed() {
    failedStack.clear();
    cout << "Failed stack cleared.\n";
}

void GatewayManager::showQueue() {
    queue.display();
}

void GatewayManager::loadSampleData() {
    addEndpoint(ServiceEndpoint(1, "/api/auth", "AuthService", 200, true), false);
    addEndpoint(ServiceEndpoint(2, "/api/users", "UserService", 150, true), false);
    addEndpoint(ServiceEndpoint(3, "/api/payments", "PaymentService", 50, false), false);

    submitRequest(ApiRequest(105, "192.168.1.2", "/api/users", "GET", 2));
    submitRequest(ApiRequest(101, "192.168.1.5", "/api/payments", "POST", 1));
    submitRequest(ApiRequest(108, "10.0.0.3", "/api/missing", "GET", 4));
    submitRequest(ApiRequest(103, "172.16.1.1", "/api/auth", "POST", 1));
}