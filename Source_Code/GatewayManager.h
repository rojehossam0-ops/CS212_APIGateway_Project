#ifndef GATEWAY_MANAGER_H
#define GATEWAY_MANAGER_H

#include "Stack.h"
#include "Queue.h"
#include "LinkedList.h"
#include "BST.h"

class GatewayManager {
private:
    RequestQueue queue;
    EndpointList endpoints;
    RequestBST indexTree;
    FailedStack failedStack;

    void merge(ApiRequest* arr, int left, int mid, int right);
    void mergeSort(ApiRequest* arr, int left, int right);

public:
    void addEndpoint(ServiceEndpoint ep, bool toFront = false);
    void deleteEndpoint(int id);
    void toggleEndpoint(int id, bool active);
    void showEndpoints();

    void submitRequest(ApiRequest req);
    void processNext();
    void processAll();
    void cancelRequest(int id);

    void searchRequest(int id);
    void showSortedByPriority();
    void showTraversals();

    void peekFailed();
    void retryFailed();
    void showFailed();
    void clearFailed();

    void showQueue();
    void loadSampleData();
};

#endif