#ifndef BST_H
#define BST_H

#include "Models.h"

struct TreeNode {
    ApiRequest req;
    TreeNode* left;
    TreeNode* right;

    TreeNode(ApiRequest r) {
        req = r;
        left = nullptr;
        right = nullptr;
    }
};

class RequestBST {
private:
    TreeNode* root;
    int count;

    TreeNode* insertRec(TreeNode* node, ApiRequest r, bool& ok);
    TreeNode* searchRec(TreeNode* node, int id);
    TreeNode* findMin(TreeNode* node);
    TreeNode* removeRec(TreeNode* node, int id, bool& ok);
    void inorderRec(TreeNode* node);
    void preorderRec(TreeNode* node);
    void postorderRec(TreeNode* node);
    void toArrayRec(TreeNode* node, ApiRequest* arr, int& idx);
    void clearRec(TreeNode* node);

public:
    RequestBST();
    ~RequestBST();

    bool isEmpty();
    int size();
    bool insert(ApiRequest r);
    ApiRequest* search(int id);
    bool updateStatus(int id, string status, string reason = "");
    bool remove(int id);
    void inorder();
    void preorder();
    void postorder();
    int toArray(ApiRequest* arr);
    void clear();
};

#endif