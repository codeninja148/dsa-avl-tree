#include <iostream>
#include <algorithm>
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

// Balance factor = height(left) - height(right)
int balanceFactor(Node* n) {
    return n ? height(n->left) - height(n->right) : 0;
}

//      y                x
//     / \              / \
//    x   C    --->    A   y
//   / \                  / \
//  A   B                B   C
Node* rotateRight(Node* y) {
    Node* x = y->left;
    Node* B = x->right;

    x->right = y;
    y->left = B;

    updateHeight(y);
    updateHeight(x);
    return x;  // new root of this subtree
}

//    x                    y
//   / \                  / \
//  A   y      --->      x   C
//     / \              / \
//    B   C            A   B
Node* rotateLeft(Node* x) {
    Node* y = x->right;
    Node* B = y->left;

    y->left = x;
    x->right = B;

    updateHeight(x);
    updateHeight(y);
    return y;  // new root of this subtree
}

// Insert a key, then check for imbalance and fix it on the way back up
Node* insert(Node* node, int key) {
    // 1. Normal BST insertion
    if (node == nullptr) return new Node(key);

    if (key < node->key)
        node->left = insert(node->left, key);
    else if (key > node->key)
        node->right = insert(node->right, key);
    else
        return node;  // duplicates are ignored

    // 2. Update height of this node
    updateHeight(node);

    // 3. Check balance factor
    int bf = balanceFactor(node);

    // 4. Fix imbalance (4 cases)
    // Left Left: right rotation
    if (bf > 1 && key < node->left->key) {
        cout << "  LL imbalance at " << node->key << " -> right rotate\n";
        return rotateRight(node);
    }
    // Right Right: left rotation
    if (bf < -1 && key > node->right->key) {
        cout << "  RR imbalance at " << node->key << " -> left rotate\n";
        return rotateLeft(node);
    }
    // Left Right: left rotate child, then right rotate node
    if (bf > 1 && key > node->left->key) {
        cout << "  LR imbalance at " << node->key << " -> left then right rotate\n";
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    // Right Left: right rotate child, then left rotate node
    if (bf < -1 && key < node->right->key) {
        cout << "  RL imbalance at " << node->key << " -> right then left rotate\n";
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;  // already balanced
}

void inorder(Node* n) {
    if (!n) return;
    inorder(n->left);
    cout << n->key << " ";
    inorder(n->right);
}

void preorder(Node* n) {
    if (!n) return;
    cout << n->key << "(bf=" << balanceFactor(n) << ") ";
    preorder(n->left);
    preorder(n->right);
}

int main() {
    Node* root = nullptr;
    int keys[] = {10, 20, 30, 40, 50, 25};  // triggers RR and RL cases
    // Try also: {30, 20, 10} for LL and {30, 10, 20} for LR

    for (int k : keys) {
        cout << "Inserting " << k << "\n";
        root = insert(root, k);
    }

    cout << "\nInorder (sorted):  ";
    inorder(root);
    cout << "\nPreorder (with balance factors): ";
    preorder(root);
    cout << "\nTree height: " << height(root) << "\n";
    return 0;
}