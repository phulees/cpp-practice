#include "AVL_Tree.h"

int getHeight(Node* n) {
    return (n ? n->height : 0);
}

void updateHeight(Node* n) {
    n->height = std::max(getHeight(n->left), getHeight(n->right)) + 1;
}

Node* rotateRight(Node* x) {
    Node* y = x->left;
    x->left = y->right;
    y->right = x;
    updateHeight(x);
    updateHeight(y);
    return y;
}

Node* rotateLeft(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    updateHeight(x);
    updateHeight(y);
    return y;
}

Node* balance(Node* x) {
    if (!x) return nullptr;
    updateHeight(x);
    int balan = getHeight(x->left) - getHeight(x->right);
    if (balan > 1) {
        if (getHeight(x->left->right) > getHeight(x->left->left)) x->left = rotateLeft(x->left);
        return rotateRight(x);
    }
    else if (balan < -1) {
        if (getHeight(x->right->left) > getHeight(x->right->right)) x->right = rotateRight(x->right);
        return rotateLeft(x);
    }
    return x;
}

Node* insert(Node* node, int key) {
    if (!node) return new Node(key);
    if (key < node->key) node->left = insert(node->left, key);
    else if (key > node->key) node->right = insert(node->right, key);
    else return node;
    return balance(node);
}
