#pragma once
#include <iostream>
#include <algorithm>

struct Node {
    int key;
    Node *left, *right;
    int height;
    Node(int k) : key(k), left(nullptr), right(nullptr), height(1) {}
};

// Hàm lấy chiều cao an toàn
int getHeight(Node* n);

// Tính lại chiều cao sau khi xoay
void updateHeight(Node* n);

// Xoay phải
Node* rotateRight(Node* x);

// Xoay trái
Node* rotateLeft(Node* x);

Node* balance(Node* n);

Node* insert(Node* node, int key);