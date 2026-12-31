#ifndef PATIENT_BST_H
#define PATIENT_BST_H

#include <iostream>
#include <string>
using namespace std;

struct TreeNode {
    int id;
    string name;
    int age;
    string disease;
    TreeNode* left;
    TreeNode* right;
};

class PatientBST {
public:
    TreeNode* root;

    PatientBST();

    TreeNode* insert(TreeNode* node, int id);
    bool search(TreeNode* node, int id);

    void inorder(TreeNode* node);
    void preorder(TreeNode* node);
    void postorder(TreeNode* node);

    TreeNode* findMin(TreeNode* node);
    TreeNode* deleteNode(TreeNode* node, int id);

    void displaySorted();
    void displayPreorder();
    void displayPostorder();

    void destroy(TreeNode* node);

    ~PatientBST();
};

#endif
