// Question 1 - Binary Search Tree
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

Node* createNode(int value) {
    Node* n = new Node;
    n->data = value;
    n->left = NULL;
    n->right = NULL;
    return n;
}

// smaller values go left, larger values go right
Node* insertNode(Node* root, int value) {
    if (root == NULL)
        return createNode(value);

    if (value < root->data)
        root->left = insertNode(root->left, value);
    else if (value > root->data)
        root->right = insertNode(root->right, value);

    return root;
}

// left, root, right - prints the values in ascending order
void inorder(Node* root) {
    if (root == NULL)
        return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

bool searchNode(Node* root, int key) {
    while (root != NULL) {
        if (key == root->data)
            return true;
        if (key < root->data)
            root = root->left;
        else
            root = root->right;
    }
    return false;
}

Node* findMin(Node* root) {
    while (root->left != NULL)
        root = root->left;
    return root;
}

Node* deleteNode(Node* root, int key) {
    if (root == NULL) {
        cout << key << " not found in the tree" << endl;
        return NULL;
    }

    if (key < root->data)
        root->left = deleteNode(root->left, key);
    else if (key > root->data)
        root->right = deleteNode(root->right, key);
    else {
        // case 1 and 2: no child or only one child
        if (root->left == NULL) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        if (root->right == NULL) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        // case 3: two children, copy the inorder successor here
        // and then remove the successor from the right subtree
        Node* successor = findMin(root->right);
        root->data = successor->data;
        root->right = deleteNode(root->right, successor->data);
    }
    return root;
}

void freeTree(Node* root) {
    if (root == NULL)
        return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

// preorder is used so that reading the file again builds the same tree
void writePreorder(Node* root, ofstream& file) {
    if (root == NULL)
        return;
    file << root->data << endl;
    writePreorder(root->left, file);
    writePreorder(root->right, file);
}

// called after every change so the file always matches the tree
void saveToFile(Node* root) {
    ofstream file("terminal_data.txt");
    if (!file) {
        cout << "Could not save to terminal_data.txt" << endl;
        return;
    }
    writePreorder(root, file);
    file.close();
    cout << "terminal_data.txt updated" << endl;
}

void display(Node* root) {
    cout << "Inorder traversal: ";
    inorder(root);
    cout << endl;
}

int readNumber(string message) {
    int n;
    cout << message;
    while (!(cin >> n)) {
        if (cin.eof())
            exit(0);
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please enter a number: ";
    }
    return n;
}

int main() {
    ifstream file("terminal_data.txt");
    if (!file) {
        cout << "Could not open terminal_data.txt" << endl;
        return 1;
    }

    Node* root = NULL;
    int value;
    while (file >> value)
        root = insertNode(root, value);
    file.close();

    display(root);

    int choice = 0;
    while (choice != 6) {
        cout << "\n1. Display\n2. Search\n3. Add\n4. Delete\n5. Modify\n6. Exit" << endl;
        choice = readNumber("Enter choice: ");

        if (choice == 1) {
            display(root);
        }
        else if (choice == 2) {
            int key = readNumber("Value to search: ");
            if (searchNode(root, key))
                cout << key << " is present in the BST" << endl;
            else
                cout << key << " is not present in the BST" << endl;
        }
        else if (choice == 3) {
            int key = readNumber("Value to add: ");
            if (searchNode(root, key))
                cout << key << " is already in the BST" << endl;
            else {
                root = insertNode(root, key);
                display(root);
                saveToFile(root);
            }
        }
        else if (choice == 4) {
            int key = readNumber("Value to delete: ");
            if (!searchNode(root, key))
                cout << key << " is not present in the BST" << endl;
            else {
                root = deleteNode(root, key);
                display(root);
                saveToFile(root);
            }
        }
        else if (choice == 5) {
            // the new value may belong somewhere else in the tree,
            // so delete the old one and insert the new one
            int oldKey = readNumber("Value to modify: ");
            int newKey = readNumber("New value: ");
            if (!searchNode(root, oldKey))
                cout << oldKey << " is not present in the BST" << endl;
            else if (searchNode(root, newKey))
                cout << newKey << " is already in the BST" << endl;
            else {
                root = deleteNode(root, oldKey);
                root = insertNode(root, newKey);
                display(root);
                saveToFile(root);
            }
        }
        else if (choice != 6)
            cout << "Invalid choice" << endl;
    }

    freeTree(root);
    return 0;
}
