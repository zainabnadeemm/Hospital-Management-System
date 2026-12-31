// ================= BINARY SEARCH TREE =================

class PatientBST {
public:
    TreeNode* root;

    PatientBST() {
        root = NULL;
    }

    TreeNode* insert(TreeNode* node, int id) {
        if (node == NULL) {
            TreeNode* newNode = new TreeNode;

            newNode->id = id;
            newNode->left = NULL;
            newNode->right = NULL;

            return newNode;
        }

        if (id < node->id) {
            node->left = insert(node->left, id);
        }
        else if (id > node->id) {
            node->right = insert(node->right, id);
        }

        return node;
    }

    bool search(TreeNode* node, int id) {
        if (node == NULL)
            return false;

        if (node->id == id)
            return true;

        if (id < node->id)
            return search(node->left, id);

        return search(node->right, id);
    }

    void inorder(TreeNode* node) {
        if (node != NULL) {
            inorder(node->left);
            cout << node->id << " ";
            inorder(node->right);
        }
    }

    void preorder(TreeNode* node) {
        if (node != NULL) {
            cout << node->id << " ";
            preorder(node->left);
            preorder(node->right);
        }
    }

    void postorder(TreeNode* node) {
        if (node != NULL) {
            postorder(node->left);
            postorder(node->right);
            cout << node->id << " ";
        }
    }

    TreeNode* findMin(TreeNode* node) {
        while (node != NULL && node->left != NULL) {
            node = node->left;
        }

        return node;
    }

    TreeNode* deleteNode(TreeNode* node, int id) {
        if (node == NULL)
            return NULL;

        if (id < node->id) {
            node->left = deleteNode(node->left, id);
        }
        else if (id > node->id) {
            node->right = deleteNode(node->right, id);
        }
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

    void displaySorted() {
        cout << "Patient IDs in sorted order: ";
        inorder(root);
        cout << endl;
    }

    void displayPreorder() {
        cout << "BST Preorder Traversal: ";
        preorder(root);
        cout << endl;
    }

    void displayPostorder() {
        cout << "BST Postorder Traversal: ";
        postorder(root);
        cout << endl;
    }

    void destroy(TreeNode* node) {
        if (node != NULL) {
            destroy(node->left);
            destroy(node->right);
            delete node;
        }
    }

    ~PatientBST() {
        destroy(root);
    }
};
