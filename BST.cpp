#include <bits/stdc++.h>
using namespace std;

struct Node {
    int key;
    Node* left;
    Node* right;

    Node(int data) {
        key = data;
        left = nullptr;
        right = nullptr;
    }
};

Node* insert(Node* root, int x) {
    if (!root) {
        return new Node(x);
    }
    if (root->key > x) root->left = insert(root->left, x);
    else if (root->key < x) root->right = insert(root->right, x);
    return root;
}

void printKey(int key, bool& isFirst) {
    if (!isFirst) cout << ' ';
    cout << key;
    isFirst = false;
}

void LNR_support(Node* root, bool& isFirst) {
    if (!root) return;
    LNR_support(root->left, isFirst);
    printKey(root->key, isFirst);
    LNR_support(root->right, isFirst);
}

void LNR(Node* root) {
    bool isFirst = true;
    LNR_support(root, isFirst);
    cout << "\n";
}

void NLR_support(Node* root, bool& isFirst) {
    if (!root) return;
    printKey(root->key, isFirst);
    NLR_support(root->left, isFirst);
    NLR_support(root->right, isFirst);
}
 
void NLR(Node* root) {
    bool isFirst = true;
    NLR_support(root, isFirst);
    cout << "\n";
}
 
void LRN_support(Node* root, bool& isFirst) {
    if (!root) return;
    LRN_support(root->left, isFirst);
    LRN_support(root->right, isFirst);
    printKey(root->key, isFirst);
}
 
void LRN(Node* root) {
    bool isFirst = true;
    LRN_support(root, isFirst);
    cout << "\n";
}

Node* binarySearchTree(Node* root, const int& x) {
    if (!root || root->key == x) return root;
    if (root->key > x) return binarySearchTree(root->left, x);
    else return binarySearchTree(root->right, x);
}

Node* minValueTree(Node* root) {
    Node* cur = root;
    while (cur && cur->left) cur = cur->left;
    return cur;
}

Node* maxValueTree(Node* root) {
    Node* cur = root;
    while (cur && cur->right) cur = cur->right;
    return cur;
}

Node* deleteNodeTree(Node* root, const int& x) {
    if (!root) return nullptr;
    if (root->key > x) root->left = deleteNodeTree(root->left, x);
    else if (root->key < x) root->right = deleteNodeTree(root->right, x);
    else {
        if (!root->left) {
            Node* temp = root->right;
            delete root;
            return temp;
        } else if (!root->right) {
            Node* temp = root->left;
            delete root;
            return temp;
        } else {
            Node* minRight = minValueTree(root->right);
            root->key = minRight->key;
            root->right = deleteNodeTree(root->right, root->key);
        }
    }
    return root;
}

int highBinaryTree(Node* root) {
    if (!root) return -1;
    return 1 + max(highBinaryTree(root->left), highBinaryTree(root->right));
}

Node* nearValueX(Node* root, const int& x) {
    if (!root) return nullptr;
    Node* closestNode = root, * cur = root;
    while (cur) {
        if (abs(cur->key - x) < abs(closestNode->key - x)) {
            closestNode = cur;
        } else if (abs(cur->key - x) == abs(closestNode->key - x)) {
            if (cur->key > closestNode->key) {
                closestNode = cur;
            }
        }
        if (cur->key == x) break;
        else if (cur->key > x) cur = cur->left;
        else cur = cur->right;
    }
    return closestNode;
}

int countNodeTree(Node* root) {
    if (!root) return 0;
    else return 1 + countNodeTree(root->left) + countNodeTree(root->right);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    Node* root = nullptr;
    int q, type;
    cin >> q;

    while (q--) {
        cin >> type;
        if (type == 1) {
            int x; cin >> x;
            root = insert(root, x);
        } else if (type == 2) {
            int x; cin >> x;
            if (binarySearchTree(root, x)) cout << "Yes\n";
            else cout << "No\n";
        } else if (type == 3) {
            int x; cin >> x;
            root = deleteNodeTree(root, x);
        } else if (type == 4) {
            cout << highBinaryTree(root) << "\n";
        } else if (type == 5) {
            LNR(root);
        } else if (type == 6) {
            NLR(root);
        } else if (type == 7) {
            LRN(root);
        } else if (type == 8) {
            int x; cin >> x;
            Node* temp = nearValueX(root, x);
            if (temp) cout << temp->key << "\n"; 
        } else {
            cout << countNodeTree(root) << "\n";
        }
    }

    return 0;
}