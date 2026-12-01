#include <iostream>
#include <algorithm>
#include <string>
using namespace std;

struct Node {
    int key;
    int height;
    Node *left, *right;
    Node(int k) : key(k), height(1), left(nullptr), right(nullptr) {}
};

int height(Node* n) { return n ? n->height : 0; }

void updateHeight(Node* n) {
    n->height = 1 + max(height(n->left), height(n->right));
}

int getBalance(Node* n) { return n ? height(n->left) - height(n->right) : 0; }

Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* B = x->right;
    x->right = y;
    y->left = B;
    updateHeight(y);
    updateHeight(x);
    return x;
}

Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* B = y->left;
    y->left = x;
    x->right = B;
    updateHeight(x);
    updateHeight(y);
    return y;
}

Node* insert(Node* node, int key) {
    if (!node) return new Node(key);

    if (key < node->key)       node->left  = insert(node->left, key);
    else if (key > node->key)  node->right = insert(node->right, key);
    else return node;

    updateHeight(node);
    int balance = getBalance(node);

    if (balance > 1 && key < node->left->key) {            // LL
        cout << "  LL imbalance at " << node->key << ": right rotate\n";
        return rightRotate(node);
    }
    if (balance < -1 && key > node->right->key) {          // RR
        cout << "  RR imbalance at " << node->key << ": left rotate\n";
        return leftRotate(node);
    }
    if (balance > 1 && key > node->left->key) {            // LR
        cout << "  LR imbalance at " << node->key << ": left rotate child, right rotate node\n";
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    if (balance < -1 && key < node->right->key) {          // RL
        cout << "  RL imbalance at " << node->key << ": right rotate child, left rotate node\n";
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    return node;
}

// Sideways print: root on the left, right subtree on top
void printTree(Node* root, int depth = 0) {
    if (!root) return;
    printTree(root->right, depth + 1);
    cout << string(depth * 6, ' ') << root->key
         << " (h=" << root->height << ", bf=" << getBalance(root) << ")\n";
    printTree(root->left, depth + 1);
}

void preorder(Node* r) {
    if (!r) return;
    cout << r->key << " ";
    preorder(r->left);
    preorder(r->right);
}

int main() {
    Node* root = nullptr;
    int keys[] = {40, 30, 50, 20, 60, 35, 45, 46, 41, 70};

    for (int k : keys) {
        cout << "Insert " << k << "\n";
        root = insert(root, k);
    }

    cout << "\nAVL tree after the 10 elements:\n";
    printTree(root);

    cout << "\nInsert 44\n";
    root = insert(root, 44);

    cout << "\nAVL tree after inserting 44:\n";
    printTree(root);

    cout << "\nPreorder: ";
    preorder(root);
    cout << "\n";
    return 0;
}