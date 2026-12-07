// Lab 7 - Task 1
// BST traversals with RIGHT branch priority:
//   Pre Order  (N R L)
//   In Order   (R N L)   -> prints the values in descending order
//   Post Order (R L N)

#include <iostream>                              // needed for cin and cout
using namespace std;                             // so we don't have to write std:: every time

struct Node                                      // one node of the tree
{
    int data;                                    // the value stored
    Node* left;                                  // smaller values go here
    Node* right;                                 // bigger values go here
};

Node* root = NULL;                               // the tree starts empty

Node* insert(Node* node, int value)              // puts a value in the right place, returns the subtree root
{
    if (node == NULL)                            // found an empty spot
    {
        Node* newNode = new Node;                // make a new node
        newNode->data = value;                   // store the value
        newNode->left = newNode->right = NULL;   // it has no children yet
        return newNode;                          // this is the new subtree
    }
    if (value < node->data)                      // smaller values go left
        node->left = insert(node->left, value);
    else if (value > node->data)                 // bigger values go right
        node->right = insert(node->right, value);
    // equal values are ignored, a BST keeps unique keys
    return node;                                 // the subtree root does not change
}

void preOrderNRL(Node* node)                     // Node, Right, Left
{
    if (node == NULL) return;                    // empty subtree, nothing to print
    cout << node->data << " ";                   // N: print this node first
    preOrderNRL(node->right);                    // R: then the right subtree
    preOrderNRL(node->left);                     // L: then the left subtree
}

void inOrderRNL(Node* node)                      // Right, Node, Left
{
    if (node == NULL) return;                    // empty subtree
    inOrderRNL(node->right);                     // R: right subtree first
    cout << node->data << " ";                   // N: then this node
    inOrderRNL(node->left);                      // L: then the left subtree
}

void postOrderRLN(Node* node)                    // Right, Left, Node
{
    if (node == NULL) return;                    // empty subtree
    postOrderRLN(node->right);                   // R: right subtree first
    postOrderRLN(node->left);                    // L: then the left subtree
    cout << node->data << " ";                   // N: this node last
}

void deleteTree(Node* node)                      // frees every node
{
    if (node == NULL) return;                    // nothing here
    deleteTree(node->left);                      // free the left side
    deleteTree(node->right);                     // free the right side
    delete node;                                 // free this node
}

int main()                                       // program starts running from here
{
    int n, value;                                // how many values and each value

    cout << "How many values do you want to insert in the BST? "; // ask for the size
    cin >> n;                                    // read it

    for (int i = 0; i < n; i++)                  // once for every value
    {
        cout << "Enter value " << i + 1 << ": "; // ask for the value
        cin >> value;                            // read it
        root = insert(root, value);              // put it in the tree
    }

    cout << "Pre Order  (NRL): ";                // label
    preOrderNRL(root);                           // print
    cout << endl;

    cout << "In Order   (RNL): ";                // label
    inOrderRNL(root);                            // print
    cout << endl;

    cout << "Post Order (RLN): ";                // label
    postOrderRLN(root);                          // print
    cout << endl;

    deleteTree(root);                            // free the memory
    return 0;                                    // tell the system the program ended fine
}
