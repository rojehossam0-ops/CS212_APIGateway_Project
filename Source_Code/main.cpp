#include <iostream>
#include <limits>
#include <string>
#include "GatewayManager.h"

using namespace std;

int readInt(string msg) {
    int x;
    while (true) {
        cout << msg;
        if (cin >> x) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cout << "Invalid number, try again.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readLine(string msg) {
    string s;
    while (true) {
        cout << msg;
        getline(cin, s);
        if (!s.empty()) {
            return s;
        }
        cout << "Input cannot be empty.\n";
    }
}

void showMenu() {
    cout << "\n========== API Gateway Manager (CS212) ==========\n";
    cout << "1. Add Endpoint (Linked List)\n";
    cout << "2. Delete Endpoint\n";
    cout << "3. Enable / Disable Endpoint\n";
    cout << "4. Show All Endpoints\n";
    cout << "5. Submit API Request (Queue + BST)\n";
    cout << "6. Process Next Request\n";
    cout << "7. Process All Requests\n";
    cout << "8. Cancel Queued Request\n";
    cout << "9. Show Request Queue\n";
    cout << "10. Search Request by ID (BST)\n";
    cout << "11. Show Tree Traversals (In/Pre/Post)\n";
    cout << "12. Sort Requests by Priority (Merge Sort)\n";
    cout << "13. View Last Failed Request (Stack Peek)\n";
    cout << "14. Retry Last Failed Request (Stack Pop)\n";
    cout << "15. Show All Failed Requests\n";
    cout << "16. Clear Failed Requests\n";
    cout << "17. Load Sample Data\n";
    cout << "0. Exit\n";
    cout << "=================================================\n";
}

int main() {
    GatewayManager gw;

    while (true) {
        showMenu();
        int choice = readInt("Choose option: ");

        if (choice == 0) {
            cout << "Program closed.\n";
            break;
        }

        switch (choice) {
            case 1: {
                int id = readInt("Endpoint ID: ");
                string path = readLine("Path (e.g. /api/orders): ");
                string service = readLine("Target Service: ");
                int limit = readInt("Rate limit: ");
                int pos = readInt("Insert at (1 = Front, 2 = Back): ");
                gw.addEndpoint(ServiceEndpoint(id, path, service, limit, true), pos == 1);
                break;
            }
            case 2:
                gw.deleteEndpoint(readInt("Endpoint ID to delete: "));
                break;
            case 3: {
                int id = readInt("Endpoint ID: ");
                int st = readInt("Status (1 = Active, 0 = Disabled): ");
                gw.toggleEndpoint(id, st == 1);
                break;
            }
            case 4:
                gw.showEndpoints();
                break;
            case 5: {
                int id = readInt("Request ID: ");
                string ip = readLine("Client IP: ");
                string path = readLine("Endpoint Path: ");
                string method = readLine("Method (GET/POST/PUT/DELETE): ");
                int prio = readInt("Priority (1 to 5): ");
                if (prio < 1 || prio > 5) {
                    prio = 3;
                }
                gw.submitRequest(ApiRequest(id, ip, path, method, prio));
                break;
            }
            case 6:
                gw.processNext();
                break;
            case 7:
                gw.processAll();
                break;
            case 8:
                gw.cancelRequest(readInt("Request ID to cancel: "));
                break;
            case 9:
                gw.showQueue();
                break;
            case 10:
                gw.searchRequest(readInt("Request ID to search: "));
                break;
            case 11:
                gw.showTraversals();
                break;
            case 12:
                gw.showSortedByPriority();
                break;
            case 13:
                gw.peekFailed();
                break;
            case 14:
                gw.retryFailed();
                break;
            case 15:
                gw.showFailed();
                break;
            case 16:
                gw.clearFailed();
                break;
            case 17:
                gw.loadSampleData();
                break;
            default:
                cout << "Invalid choice.\n";
                break;
        }
    }

    return 0;
}