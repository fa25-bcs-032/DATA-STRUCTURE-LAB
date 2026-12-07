// Lab 7 - Task 3
// Delete a node from a BST. Three cases:
//   Case 1: node has no child    -> just remove it
//   Case 2: node has one child   -> replace the node with its child
//   Case 3: node has two children -> copy the smallest value of the right subtree
//                                    (in-order successor) into it, then delete that successor

#include <iostream>                              // needed for cin and cout
using namespace std;                             // so we don't have to write std:: every time

struct Node                                      // one node of the tree
{
    int data;                                    // the value stored
    Node* left;                                  // smaller values go here
    Node* right;                                 // bigger values go here
};

Node* root = NULL;                               // the tree starts empty

Node* insert(Node* node, int value)              // puts a value in the right place
{
    if (node == NULL)                            // found an empty spot
    {
        Node* newNode = new Node;                // make a new node
        newNode->data = value;                   // store the value
        newNode->left = newNode->right = NULL;   // no children yet
        return newNode;                          // the new subtree
    }
    if (value < node->data)                      // smaller goes left
        node->left = insert(node->left, value);
    else if (value > node->data)                 // bigger goes right
        node->right = insert(node->right, value);
    return node;                                 // subtree root stays the same
}

Node* findMin(Node* node)                        // smallest value is the left-most node
{
    while (node->left != NULL)                   // keep going left
        node = node->left;
    return node;                                 // the left-most node
}

Node* removeMin(Node* node)                      // removes the left-most node of a subtree
{
    if (node->left == NULL)                      // this is the smallest node
    {
        Node* rightChild = node->right;          // it can only have a right child
        delete node;                             // free it
        return rightChild;                       // its right child takes its place
    }
    node->left = removeMin(node->left);          // keep going left
    return node;                                 // this subtree root stays the same
}

Node* deleteNode(Node* node, int key, bool& found) // deletes key, returns the new subtree root
{
    if (node == NULL)                            // reached the end without finding the key
        return NULL;

    if (key < node->data)                        // key is on the left side
        node->left = deleteNode(node->left, key, found);
    else if (key > node->data)                   // key is on the right side
        node->right = deleteNode(node->right, key, found);
    else                                         // this is the node to delete
    {
        found = true;                            // remember that we found it

        if (node->left == NULL && node->right == NULL) // Case 1: no child
        {
            cout << "Case 1: node has no child" << endl;
            delete node;                         // free it
            return NULL;                         // parent now points to nothing
        }
        else if (node->left == NULL)             // Case 2: only a right child
        {
            cout << "Case 2: node has one child" << endl;
            Node* child = node->right;           // keep the child
            delete node;                         // free the node
            return child;                        // child takes its place
        }
        else if (node->right == NULL)            // Case 2: only a left child
        {
            cout << "Case 2: node has one child" << endl;
            Node* child = node->left;            // keep the child
            delete node;                         // free the node
            return child;                        // child takes its place
        }
        else                                     // Case 3: two children
        {
            cout << "Case 3: node has two children" << endl;
            Node* successor = findMin(node->right); // smallest value in the right subtree
            node->data = successor->data;        // copy it into this node
            node->right = removeMin(node->right); // now remove the successor from the right subtree
        }
    }
    return node;                                 // return the (maybe changed) subtree root
}

void inOrder(Node* node)                         // prints the tree in sorted order
{
    if (node == NULL) return;
    inOrder(node->left);
    cout << node->data << " ";
    inOrder(node->right);
}

void deleteTree(Node* node)                      // frees every node
{
    if (node == NULL) return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

int main()                                       // program starts running from here
{
    int n, value, choice;                        // size, each value, menu choice

    cout << "How many values do you want to insert in the BST? "; // ask for the size
    cin >> n;                                    // read it

    for (int i = 0; i < n; i++)                  // once for every value
    {
        cout << "Enter value " << i + 1 << ": "; // ask for the value
        cin >> value;                            // read it
        root = insert(root, value);              // add it to the tree
    }

    do
    {
        cout << "\nBST (In Order): ";            // show the tree each time
        inOrder(root);
        cout << endl;

        cout << "1. Delete a value\n0. Exit\nEnter choice: "; // menu
        cin >> choice;                           // read the choice

        if (choice == 1)
        {
            cout << "Enter value to delete: ";   // ask which value
            cin >> value;                        // read it
            bool found = false;                  // set to true if the value exists
            root = deleteNode(root, value, found); // try to delete it
            if (found)
                cout << value << " deleted successfully" << endl;
            else
                cout << value << " not found in the BST" << endl;
        }
    } while (choice != 0);                       // repeat until 0

    deleteTree(root);                            // free the memory
    return 0;                                    // tell the system the program ended fine
}
