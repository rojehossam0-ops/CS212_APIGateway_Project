#ifndef MODELS_H
#define MODELS_H

#include <string>

using namespace std;

struct ApiRequest {
    int requestId;
    string clientIp;
    string endpointPath;
    string method;
    int priority;      // 1 = high, 5 = low
    string status;        // QUEUED, PROCESSED, FAILED
    string failureReason;

    ApiRequest() {
        requestId = 0;
        clientIp = "";
        endpointPath = "";
        method = "GET";
        priority = 3;
        status = "QUEUED";
        failureReason = "";
    }

    ApiRequest(int id, string ip, string path, string httpMethod, int prio = 3) {
        requestId = id;
        clientIp = ip;
        endpointPath = path;
        method = httpMethod;
        priority = prio;
        status = "QUEUED";
        failureReason = "";
    }
};

struct ServiceEndpoint {
    int endpointId;
    string path;
    string targetService;
    int rateLimit;
    bool isActive;

    ServiceEndpoint() {
        endpointId = 0;
        path = "";
        targetService = "";
        rateLimit = 100;
        isActive = true;
    }

    ServiceEndpoint(int id, string epPath, string service, int limit, bool active = true) {
        endpointId = id;
        path = epPath;
        targetService = service;
        rateLimit = limit;
        isActive = active;
    }
};

#endif