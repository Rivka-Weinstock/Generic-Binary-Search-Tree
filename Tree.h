
#pragma once
#include <iostream>
using namespace std;

template <typename T>
class Tree {
protected:

    class Node {
    public:
        Node* left;
        Node* right;
        T value;
        Node(T val) : value(val), left(nullptr), right(nullptr) {}
        Node(T val, Node* l, Node* r) : value(val), left(l), right(r) {}
    };

    Node* root;

public:
    Tree() { root = nullptr; }
    ~Tree();
    bool isEmpty() const;
    void clear() { clear(root); root = nullptr; }
    void preOrder() { preOrder(root); }
    void inOrder() { inOrder(root); }
    void postOrder() { postOrder(root); }
    virtual void process(T val) { cout << val << " "; }
    virtual void add(T val) = 0;
    virtual bool search(T val) = 0;
    virtual void remove(T val) = 0;

 
    int leaves();
    int height();
    void reflect();
    int onlyLeftSon();

private:
    
    int onlyLeftSonRec(Node* root);
    void reflectRec(Node* root);
    int heightRec(Node* root);
    int numLeaves(Node* root);

    void clear(Node* current);
    void preOrder(Node* current);
    void inOrder(Node* current);
    void postOrder(Node* current);
};


template <typename T>
Tree<T>::~Tree() {
    if (root != nullptr)
        clear(root);
}

template <typename T>
void Tree<T>::clear(Node* current) {
    if (current) {
        clear(current->left);
        clear(current->right);
        delete current;
    }
}

template <typename T>
bool Tree<T>::isEmpty() const {
    return root == nullptr;
}

template <typename T>
void Tree<T>::preOrder(Node* current) {
    if (current) {
        process(current->value);
        preOrder(current->left);
        preOrder(current->right);
    }
}

template <typename T>
void Tree<T>::inOrder(Node* current) {
    if (current) {
        inOrder(current->left);
        process(current->value);
        inOrder(current->right);
    }
}

template <typename T>
void Tree<T>::postOrder(Node* current) {
    if (current) {
        postOrder(current->left);
        postOrder(current->right);
        process(current->value);
    }
}


template<typename T>
int Tree<T>::numLeaves(Node* root) {
    if (!root) return 0;
    if (!root->left && !root->right)
        return 1;
    return numLeaves(root->left) + numLeaves(root->right);
}

template<typename T>
int Tree<T>::leaves() {
    return numLeaves(root);
}

template<typename T>
int Tree<T>::heightRec(Node* root) {
    if (!root) return -1;
    int l = heightRec(root->left);
    int r = heightRec(root->right);
    return 1 + max(l, r);
}

template<typename T>
int Tree<T>::height() {
    return heightRec(root);
}

template<typename T>
void Tree<T>::reflectRec(Node* root) {
    if (!root) return;
    Node* temp = root->left;
    root->left = root->right;
    root->right = temp;
    reflectRec(root->left);
    reflectRec(root->right);
}

template<typename T>
void Tree<T>::reflect() {
    reflectRec(root);
}

template<typename T>
int Tree<T>::onlyLeftSonRec(Node* root) {
    if (!root) return 0;
    int count = 0;
    if (root->left && !root->right)
        count = 1;
    return count + onlyLeftSonRec(root->left) + onlyLeftSonRec(root->right);
}

template<typename T>
int Tree<T>::onlyLeftSon() {
    return onlyLeftSonRec(root);
}
