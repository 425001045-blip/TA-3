#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED

#include <iostream>
#include "Asset.h"
using namespace std;

class BST {
private:
    struct Node {
        Asset* asset;
        Node* left;
        Node* right;

        Node(Asset* a) {
            asset = a;
            left = NULL;
            right = NULL;
        }
    };

    Node* root;

    Node* insert(Node* node, Asset* asset) {
        if (node == NULL) {
            return new Node(asset);
        }

        if (asset->id < node->asset->id) {
            node->left = insert(node->left, asset);
        }
        else if (asset->id > node->asset->id) {
            node->right = insert(node->right, asset);
        }

        return node;
    }

    Asset* search(Node* node, int id, int& steps) {
        if (node == NULL) {
            return NULL;
        }

        steps++;

        if (node->asset->id == id) {
            return node->asset;
        }

        if (id < node->asset->id) {
            return search(node->left, id, steps);
        }

        return search(node->right, id, steps);
    }

    void inorder(Node* node) {
        if (node == NULL) {
            return;
        }

        inorder(node->left);

        cout << node->asset->id << " - "
             << node->asset->name << endl;

        inorder(node->right);
    }

    void destroy(Node* node) {
        if (node == NULL) {
            return;
        }

        destroy(node->left);
        destroy(node->right);

        delete node;
    }

public:
    BST() {
        root = NULL;
    }

    void insertAsset(Asset* asset) {
        root = insert(root, asset);
    }

    Asset* searchAsset(int id, int& steps) {
        steps = 0;
        return search(root, id, steps);
    }

    void displayInorder() {
        inorder(root);
    }

    ~BST() {
        destroy(root);
    }
};



#endif // BST_H_INCLUDED
