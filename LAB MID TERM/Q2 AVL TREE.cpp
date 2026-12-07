// Lab Midterm (Group B) - Question 2 (Part B)
// Complete AVL tree: BST insertion + automatic handling of all four cases (LL, RR, LR, RL).
// Inserts: 90, 30, 80, 70, 50, 60, 40, 100, 120, 20, 10, 110
// Whenever a rotation happens the program prints the first unbalanced node, its balance
// factor, the case name, and draws the tree right after that rebalancing step.
// (The manual trace with tree drawings for Part A is in "TRACES AND DIAGRAMS.md".)

#include <iostream>                              // needed for cout
using namespace std;                             // so we don't have to write std:: every time

struct Node
{
    int key;                                     // the value stored
    Node* left;                                  // smaller keys
    Node* right;                                 // bigger keys
    int height;                                  // height of this node, a leaf is 1
};

Node* root = NULL;                               // the whole tree, used for drawing after rotations
bool rotated = false;                            // set when the current insertion needed a rotation

int height(Node* n)                              // height of a node, 0 for NULL
{
    if (n == NULL) return 0;
    return n->height;
}

int maxOf(int a, int b) { return (a > b) ? a : b; }

void updateHeight(Node* n)                       // height = 1 + taller child
{
    n->height = 1 + maxOf(height(n->left), height(n->right));
}

int getBalance(Node* n)                          // balance factor = left height - right height
{
    if (n == NULL) return 0;
    return height(n->left) - height(n->right);
}

Node* rightRotate(Node* y)                       // fixes the LL case
{
    Node* x = y->left;                           // left child moves up
    Node* T2 = x->right;                         // its right subtree moves across
    x->right = y;                                // y becomes the right child of x
    y->left = T2;                                // T2 becomes the left child of y
    updateHeight(y);                             // y is lower, update it first
    updateHeight(x);
    return x;                                    // new subtree root
}

Node* leftRotate(Node* x)                        // fixes the RR case
{
    Node* y = x->right;                          // right child moves up
    Node* T2 = y->left;                          // its left subtree moves across
    y->left = x;                                 // x becomes the left child of y
    x->right = T2;                               // T2 becomes the right child of x
    updateHeight(x);                             // x is lower, update it first
    updateHeight(y);
    return y;                                    // new subtree root
}

Node* newNode(int key)
{
    Node* n = new Node;
    n->key = key;
    n->left = n->right = NULL;
    n->height = 1;
    return n;
}

Node* insert(Node* node, int key)
{
    if (node == NULL)                            // 1. normal BST insertion
        return newNode(key);
    if (key < node->key)
        node->left = insert(node->left, key);
    else if (key > node->key)
        node->right = insert(node->right, key);
    else
        return node;                             // duplicate keys are not inserted

    updateHeight(node);                          // 2. update the height on the way back up
    int balance = getBalance(node);              // 3. check the balance factor

    // the first node found unbalanced on the way back up is the lowest unbalanced node
    if (balance > 1 && key < node->left->key)    // LL case
    {
        cout << "   Unbalanced node: " << node->key << " (balance factor = " << balance
             << ")  -> LL case -> Right rotation at " << node->key << endl;
        rotated = true;
        return rightRotate(node);
    }
    if (balance < -1 && key > node->right->key)  // RR case
    {
        cout << "   Unbalanced node: " << node->key << " (balance factor = " << balance
             << ")  -> RR case -> Left rotation at " << node->key << endl;
        rotated = true;
        return leftRotate(node);
    }
    if (balance > 1 && key > node->left->key)    // LR case
    {
        cout << "   Unbalanced node: " << node->key << " (balance factor = " << balance
             << ")  -> LR case -> Left rotation at " << node->left->key
             << ", then Right rotation at " << node->key << endl;
        rotated = true;
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    if (balance < -1 && key < node->right->key)  // RL case
    {
        cout << "   Unbalanced node: " << node->key << " (balance factor = " << balance
             << ")  -> RL case -> Right rotation at " << node->right->key
             << ", then Left rotation at " << node->key << endl;
        rotated = true;
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    return node;                                 // already balanced
}

void preorder(Node* r)                           // Node, Left, Right
{
    if (r == NULL) return;
    cout << r->key << " ";
    preorder(r->left);
    preorder(r->right);
}

void inorder(Node* r)                            // Left, Node, Right (sorted)
{
    if (r == NULL) return;
    inorder(r->left);
    cout << r->key << " ";
    inorder(r->right);
}

void drawTree(Node* r, int space)                // draws the tree sideways: root on the left,
{                                                // right subtree above, left subtree below
    if (r == NULL) return;
    space += 8;
    drawTree(r->right, space);
    cout << endl;
    for (int i = 8; i < space; i++) cout << " ";
    cout << r->key << "(bf=" << getBalance(r) << ")" << endl;
    drawTree(r->left, space);
}

void freeTree(Node* r)                           // memory cleanup
{
    if (r == NULL) return;
    freeTree(r->left);
    freeTree(r->right);
    delete r;
}

int main()
{
    int keys[] = {90, 30, 80, 70, 50, 60, 40, 100, 120, 20, 10, 110};
    int n = sizeof(keys) / sizeof(keys[0]);

    for (int i = 0; i < n; i++)
    {
        cout << "Insert " << keys[i] << endl;
        rotated = false;
        root = insert(root, keys[i]);
        if (rotated)                             // draw the tree right after each rebalancing step
        {
            cout << "   Tree after rebalancing (sideways, root on the left):";
            drawTree(root, 0);
            cout << "   Preorder: ";
            preorder(root);
            cout << endl;
        }
        else
            cout << "   No rotation needed" << endl;
    }

    cout << "\n===== FINAL AVL TREE =====";
    drawTree(root, 0);
    cout << "\nPreorder : ";
    preorder(root);
    cout << "\nInorder  : ";
    inorder(root);
    cout << "\nHeight   : " << height(root) << endl;

    freeTree(root);
    return 0;
}
