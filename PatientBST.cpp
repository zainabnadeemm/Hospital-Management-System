#include <iostream>
#include "PatientBST.h"
using namespace std;

// Constructor
PatientBST::PatientBST() {
    root = NULL;
}

// Insert
TreeNode* PatientBST::insert(TreeNode* node, int id) {
    if (node == NULL) {
        TreeNode* newNode = new TreeNode;
        newNode->id = id;
        newNode->left = NULL;
        newNode->right = NULL;
        return newNode;
    }

    if (id < node->id)
        node->left = insert(node->left, id);
    else if (id > node->id)
        node->right = insert(node->right, id);

    return node;
}

// Search
bool PatientBST::search(TreeNode* node, int id) {
    if (node == NULL)
        return false;

    if (node->id == id)
        return true;

    if (id < node->id)
        return search(node->left, id);

    return search(node->right, id);
}

// Inorder
void PatientBST::inorder(TreeNode* node) {
    if (node != NULL) {
        inorder(node->left);
        cout << node->id << " ";
        inorder(node->right);
    }
}

// Preorder
void PatientBST::preorder(TreeNode* node) {
    if (node != NULL) {
        cout << node->id << " ";
        preorder(node->left);
        preorder(node->right);
    }
}

// Postorder
void PatientBST::postorder(TreeNode* node) {
    if (node != NULL) {
        postorder(node->left);
        postorder(node->right);
        cout << node->id << " ";
    }
}

// Find Minimum
TreeNode* PatientBST::findMin(TreeNode* node) {
    while (node != NULL && node->left != NULL)
        node = node->left;

    return node;
}

// Delete Node
TreeNode* PatientBST::deleteNode(TreeNode* node, int id) {
    if (node == NULL)
        return NULL;

    if (id < node->id)
        node->left = deleteNode(node->left, id);
    else if (id > node->id)
        node->right = deleteNode(node->right, id);
    else {
        if (node->left == NULL) {
            TreeNode* temp = node->right;
            delete node;
            return temp;
        }
        else if (node->right == NULL) {
            TreeNode* temp = node->left;
            delete node;
            return temp;
        }

        TreeNode* temp = findMin(node->right);
        node->id = temp->id;
        node->right = deleteNode(node->right, temp->id);
    }

    return node;
}

// Display Sorted
void PatientBST::displaySorted() {
    cout << "Patient IDs in sorted order: ";
    inorder(root);
    cout << endl;
}

// Display Preorder
void PatientBST::displayPreorder() {
    cout << "BST Preorder Traversal: ";
    preorder(root);
    cout << endl;
}

// Display Postorder
void PatientBST::displayPostorder() {
    cout << "BST Postorder Traversal: ";
    postorder(root);
    cout << endl;
}

// Destroy Tree
void PatientBST::destroy(TreeNode* node) {
    if (node != NULL) {
        destroy(node->left);
        destroy(node->right);
        delete node;
    }
}

// Destructor
PatientBST::~PatientBST() {
    destroy(root);
    root = NULL;
}
