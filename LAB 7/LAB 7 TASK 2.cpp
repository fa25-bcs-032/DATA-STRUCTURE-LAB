// Lab 7 - Task 2
// Print and count the leaf nodes of a BST.
// A leaf node is a node that has no left child and no right child.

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
        return newNode;                          // this is the new subtree
    }
    if (value < node->data)                      // smaller goes left
        node->left = insert(node->left, value);
    else if (value > node->data)                 // bigger goes right
        node->right = insert(node->right, value);
    return node;                                 // subtree root stays the same
}

int printAndCountLeaves(Node* node)              // prints each leaf and returns how many there are
{
    if (node == NULL)                            // empty subtree has no leaves
        return 0;

    if (node->left == NULL && node->right == NULL) // no children, so this is a leaf
    {
        cout << node->data << " ";               // print the leaf
        return 1;                                // it counts as one leaf
    }

    return printAndCountLeaves(node->left) +     // leaves on the left side
           printAndCountLeaves(node->right);     // plus leaves on the right side
}

void inOrder(Node* node)                         // prints the tree in sorted order
{
    if (node == NULL) return;                    // empty subtree
    inOrder(node->left);                         // left first
    cout << node->data << " ";                   // then this node
    inOrder(node->right);                        // then right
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
    int n, value;                                // how many values and each value

    cout << "How many values do you want to insert in the BST? "; // ask for the size
    cin >> n;                                    // read it

    for (int i = 0; i < n; i++)                  // once for every value
    {
        cout << "Enter value " << i + 1 << ": "; // ask for the value
        cin >> value;                            // read it
        root = insert(root, value);              // add it to the tree
    }

    cout << "BST (In Order): ";                  // label
    inOrder(root);                               // show the tree
    cout << endl;

    cout << "Leaf nodes: ";                      // label
    int count = printAndCountLeaves(root);       // print the leaves and count them
    cout << endl;
    cout << "Total leaf nodes = " << count << endl; // show the count

    deleteTree(root);                            // free the memory
    return 0;                                    // tell the system the program ended fine
}
