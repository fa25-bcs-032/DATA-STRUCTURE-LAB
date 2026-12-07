// Lab 8 - Task 1
// AVL Tree with all four types of rotations:
//   LL case -> single Right rotation
//   RR case -> single Left rotation
//   LR case -> Left rotation on the left child, then Right rotation
//   RL case -> Right rotation on the right child, then Left rotation
// The program prints which rotation was used every time the tree is rebalanced.

#include <iostream>                              // needed for cin and cout
using namespace std;                             // so we don't have to write std:: every time

struct Node                                      // one node of the AVL tree
{
    int data;                                    // the value stored
    Node* left;                                  // smaller values
    Node* right;                                 // bigger values
    int height;                                  // height of this node (a leaf has height 1)
};

int height(Node* node)                           // height of a node, 0 for an empty subtree
{
    if (node == NULL) return 0;
    return node->height;
}

int maxOf(int a, int b)                          // the bigger of two numbers
{
    return (a > b) ? a : b;
}

void updateHeight(Node* node)                    // recalculates the height from the children
{
    node->height = 1 + maxOf(height(node->left), height(node->right));
}

int getBalance(Node* node)                       // left height minus right height
{
    if (node == NULL) return 0;
    return height(node->left) - height(node->right);
}

Node* rotateRight(Node* y)                       // used for the LL case
{
    //        y              x
    //       / \            / \ .
    //      x   T3   -->   T1  y
    //     / \                / \ .
    //    T1  T2             T2  T3
    Node* x = y->left;                           // x moves up
    Node* T2 = x->right;                         // this subtree changes parent

    x->right = y;                                // y goes down to the right of x
    y->left = T2;                                // T2 becomes y's left child

    updateHeight(y);                             // y is lower now, update it first
    updateHeight(x);                             // then x
    return x;                                    // x is the new root of this subtree
}

Node* rotateLeft(Node* x)                        // used for the RR case
{
    //      x                  y
    //     / \                / \ .
    //    T1  y      -->     x   T3
    //       / \            / \ .
    //      T2  T3         T1  T2
    Node* y = x->right;                          // y moves up
    Node* T2 = y->left;                          // this subtree changes parent

    y->left = x;                                 // x goes down to the left of y
    x->right = T2;                               // T2 becomes x's right child

    updateHeight(x);                             // x is lower now, update it first
    updateHeight(y);                             // then y
    return y;                                    // y is the new root of this subtree
}

Node* newNode(int value)                         // makes a fresh leaf node
{
    Node* node = new Node;
    node->data = value;
    node->left = node->right = NULL;
    node->height = 1;                            // a new leaf has height 1
    return node;
}

Node* insert(Node* node, int value)              // normal BST insert, then rebalance on the way back
{
    if (node == NULL)                            // empty spot found
        return newNode(value);

    if (value < node->data)                      // go left
        node->left = insert(node->left, value);
    else if (value > node->data)                 // go right
        node->right = insert(node->right, value);
    else                                         // duplicates are not allowed
        return node;

    updateHeight(node);                          // this node's height may have changed
    int balance = getBalance(node);              // check if it is unbalanced

    if (balance > 1 && value < node->left->data) // LL case
    {
        cout << "  LL case at " << node->data << " -> Right rotation" << endl;
        return rotateRight(node);
    }
    if (balance < -1 && value > node->right->data) // RR case
    {
        cout << "  RR case at " << node->data << " -> Left rotation" << endl;
        return rotateLeft(node);
    }
    if (balance > 1 && value > node->left->data) // LR case
    {
        cout << "  LR case at " << node->data << " -> Left-Right rotation" << endl;
        node->left = rotateLeft(node->left);     // first make it an LL case
        return rotateRight(node);                // then fix it like LL
    }
    if (balance < -1 && value < node->right->data) // RL case
    {
        cout << "  RL case at " << node->data << " -> Right-Left rotation" << endl;
        node->right = rotateRight(node->right);  // first make it an RR case
        return rotateLeft(node);                 // then fix it like RR
    }

    return node;                                 // already balanced
}

void preOrder(Node* node)                        // N L R, shows the shape of the tree
{
    if (node == NULL) return;
    cout << node->data << " ";
    preOrder(node->left);
    preOrder(node->right);
}

void inOrder(Node* node)                         // L N R, sorted order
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
    Node* root = NULL;                           // the tree starts empty
    int n, value;                                // how many values and each value

    cout << "How many values do you want to insert in the AVL tree? "; // ask for the size
    cin >> n;                                    // read it

    for (int i = 0; i < n; i++)                  // once for every value
    {
        cout << "Enter value " << i + 1 << ": "; // ask for the value
        cin >> value;                            // read it
        root = insert(root, value);              // insert and rebalance
    }

    cout << "\nPre Order : ";                    // shows the balanced shape
    preOrder(root);
    cout << "\nIn Order  : ";                    // sorted values
    inOrder(root);
    cout << "\nHeight of tree: " << height(root) << endl; // final height

    deleteTree(root);                            // free the memory
    return 0;                                    // tell the system the program ended fine
}
