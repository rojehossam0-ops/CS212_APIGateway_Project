#include "BST.h"
#include <iostream>

using namespace std;

RequestBST::RequestBST() {
    root = nullptr;
    count = 0;
}

RequestBST::~RequestBST() {
    clear();
}

bool RequestBST::isEmpty() {
    return root == nullptr;
}

int RequestBST::size() {
    return count;
}

TreeNode* RequestBST::insertRec(TreeNode* node, ApiRequest r, bool& ok) {
    if (node == nullptr) {
        ok = true;
        count++;
        return new TreeNode(r);
    }
    if (r.requestId < node->req.requestId) {
        node->left = insertRec(node->left, r, ok);
    } else if (r.requestId > node->req.requestId) {
        node->right = insertRec(node->right, r, ok);
    } else {
        ok = false;
    }
    return node;
}

bool RequestBST::insert(ApiRequest r) {
    bool ok = false;
    root = insertRec(root, r, ok);
    return ok;
}

TreeNode* RequestBST::searchRec(TreeNode* node, int id) {
    if (node == nullptr || node->req.requestId == id) {
        return node;
    }
    if (id < node->req.requestId) {
        return searchRec(node->left, id);
    }
    return searchRec(node->right, id);
}

ApiRequest* RequestBST::search(int id) {
    TreeNode* res = searchRec(root, id);
    if (res == nullptr) {
        return nullptr;
    }
    return &(res->req);
}

bool RequestBST::updateStatus(int id, string status, string reason) {
    ApiRequest* found = search(id);
    if (found == nullptr) {
        return false;
    }
    found->status = status;
    found->failureReason = reason;
    return true;
}

TreeNode* RequestBST::findMin(TreeNode* node) {
    while (node != nullptr && node->left != nullptr) {
        node = node->left;
    }
    return node;
}

TreeNode* RequestBST::removeRec(TreeNode* node, int id, bool& ok) {
    if (node == nullptr) {
        return nullptr;
    }
    if (id < node->req.requestId) {
        node->left = removeRec(node->left, id, ok);
    } else if (id > node->req.requestId) {
        node->right = removeRec(node->right, id, ok);
    } else {
        ok = true;
        count--;

        if (node->left == nullptr && node->right == nullptr) {
            delete node;
            return nullptr;
        }
        if (node->left == nullptr) {
            TreeNode* temp = node->right;
            delete node;
            return temp;
        }
        if (node->right == nullptr) {
            TreeNode* temp = node->left;
            delete node;
            return temp;
        }

        TreeNode* succ = findMin(node->right);
        node->req = succ->req;
        bool dummy = false;
        count++;
        node->right = removeRec(node->right, succ->req.requestId, dummy);
    }
    return node;
}

bool RequestBST::remove(int id) {
    bool ok = false;
    root = removeRec(root, id, ok);
    return ok;
}

void RequestBST::inorderRec(TreeNode* node) {
    if (node == nullptr) {
        return;
    }
    inorderRec(node->left);
    cout << "Req ID: " << node->req.requestId
         << " | " << node->req.method << " " << node->req.endpointPath
         << " | Priority: " << node->req.priority
         << " | Status: " << node->req.status << "\n";
    inorderRec(node->right);
}

void RequestBST::preorderRec(TreeNode* node) {
    if (node == nullptr) {
        return;
    }
    cout << node->req.requestId << " ";
    preorderRec(node->left);
    preorderRec(node->right);
}

void RequestBST::postorderRec(TreeNode* node) {
    if (node == nullptr) {
        return;
    }
    postorderRec(node->left);
    postorderRec(node->right);
    cout << node->req.requestId << " ";
}

void RequestBST::inorder() {
    if (isEmpty()) {
        cout << "BST is empty.\n";
        return;
    }
    cout << "\n--- BST Inorder (Sorted by Request ID) ---\n";
    inorderRec(root);
}

void RequestBST::preorder() {
    if (isEmpty()) {
        cout << "BST is empty.\n";
        return;
    }
    cout << "Preorder: ";
    preorderRec(root);
    cout << "\n";
}

void RequestBST::postorder() {
    if (isEmpty()) {
        cout << "BST is empty.\n";
        return;
    }
    cout << "Postorder: ";
    postorderRec(root);
    cout << "\n";
}

void RequestBST::toArrayRec(TreeNode* node, ApiRequest* arr, int& idx) {
    if (node == nullptr) {
        return;
    }
    toArrayRec(node->left, arr, idx);
    arr[idx++] = node->req;
    toArrayRec(node->right, arr, idx);
}

int RequestBST::toArray(ApiRequest* arr) {
    int idx = 0;
    toArrayRec(root, arr, idx);
    return idx;
}

void RequestBST::clearRec(TreeNode* node) {
    if (node == nullptr) {
        return;
    }
    clearRec(node->left);
    clearRec(node->right);
    delete node;
}

void RequestBST::clear() {
    clearRec(root);
    root = nullptr;
    count = 0;
}