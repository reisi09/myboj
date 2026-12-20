#include <bits/stdc++.h>
using namespace std;

struct node {
    int data;
    struct node *left, *right, *par;
};

class binary_search_tree {
private:
    node *root;
public:
    binary_search_tree() {
        root = nullptr;
    }
    void insert(int value);
    void postOrder(struct node* Node);
    struct node* GetRoot();
};

int main(void) {
    class binary_search_tree bst = binary_search_tree();
    int number;
    while (cin >> number) {
        bst.insert(number);
    }
    bst.postOrder(bst.GetRoot());
    return 0;
}

void binary_search_tree::insert(int value) {
    node* addnode = new node;
    addnode->data = value;
    addnode->left = nullptr;
    addnode->right = nullptr;
    addnode->par = nullptr;

    if (this->root == nullptr) {
        this->root = addnode;
        return;
    }

    node* curNode = this->root;
    while (true) {
        if (curNode->data > value) {
            if (curNode->left == nullptr) {
                addnode->par = curNode;
                curNode->left = addnode;
                return;
            } else {
                curNode = curNode->left;
            }
        } else if (curNode->data < value) {
            if (curNode->right == nullptr) {
                addnode->par = curNode;
                curNode->right = addnode;
                return;
            } else {
                curNode = curNode->right;
            }
        } else {
            // Value already exists in the tree, no duplicates allowed.
            delete addnode;
            return;
        }
    }
}

void binary_search_tree::postOrder(struct node* Node) {
    if (Node == nullptr) return;
    postOrder(Node->left);
    postOrder(Node->right);
    cout << Node->data << "\n";
}

struct node* binary_search_tree::GetRoot() {
    return this->root;
}
