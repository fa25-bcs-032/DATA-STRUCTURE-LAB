// Lab 8 - Task 2
// Level order traversal (Breadth First) of an AVL tree.
// Nodes are visited level by level from top to bottom, left to right, using a queue.

#include <iostream>                              // needed for cin and cout
using namespace std;                             // so we don't have to write std:: every time

struct Node                                      // one node of the AVL tree
{
    int data;                                    // the value stored
    Node* left;                                  // smaller values
    Node* right;                                 // bigger values
    int height;                                  // height of this node
};

// ---------------- simple linked queue that holds tree nodes ----------------

struct QNode                                     // one item in the queue
{
    Node* treeNode;                              // the tree node waiting to be visited
    QNode* next;                                 // the item behind it
};

QNode* qFront = NULL;                            // front of the queue
QNode* qRear = NULL;                             // rear of the queue

void enqueue(Node* t)                            // add a tree node at the rear
{
    QNode* q = new QNode;
    q->treeNode = t;
    q->next = NULL;
    if (qRear == NULL)                           // queue was empty
        qFront = qRear = q;
    else
    {
        qRear->next = q;
        qRear = q;
    }
}

Node* dequeue()                                  // remove a tree node from the front
{
    QNode* temp = qFront;
    Node* t = temp->treeNode;
    qFront = qFront->next;
    if (qFront == NULL)                          // queue became empty
        qRear = NULL;
    delete temp;
    return t;
}

bool queueEmpty()
{
    return qFront == NULL;
}

// ---------------- AVL tree ----------------

int height(Node* node)
{
    if (node == NULL) return 0;
    return node->height;
}

int maxOf(int a, int b)
{
    return (a > b) ? a : b;
}

void updateHeight(Node* node)
{
    node->height = 1 + maxOf(height(node->left), height(node->right));
}

int getBalance(Node* node)
{
    if (node == NULL) return 0;
    return height(node->left) - height(node->right);
}

Node* rotateRight(Node* y)
{
    Node* x = y->left;
    Node* T2 = x->right;
    x->right = y;
    y->left = T2;
    updateHeight(y);
    updateHeight(x);
    return x;
}

Node* rotateLeft(Node* x)
{
    Node* y = x->right;
    Node* T2 = y->left;
    y->left = x;
    x->right = T2;
    updateHeight(x);
    updateHeight(y);
    return y;
}

Node* insert(Node* node, int value)              // AVL insert with all 4 rotation cases
{
    if (node == NULL)
    {
        Node* n = new Node;
        n->data = value;
        n->left = n->right = NULL;
        n->height = 1;
        return n;
    }
    if (value < node->data)
        node->left = insert(node->left, value);
    else if (value > node->data)
        node->right = insert(node->right, value);
    else
        return node;                             // no duplicates

    updateHeight(node);
    int balance = getBalance(node);

    if (balance > 1 && value < node->left->data)   // LL
        return rotateRight(node);
    if (balance < -1 && value > node->right->data) // RR
        return rotateLeft(node);
    if (balance > 1 && value > node->left->data)   // LR
    {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    if (balance < -1 && value < node->right->data) // RL
    {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    return node;
}

void levelOrder(Node* root)                      // prints the tree one level per line
{
    if (root == NULL)                            // nothing to print
    {
        cout << "Tree is empty" << endl;
        return;
    }

    enqueue(root);                               // start with the root
    int level = 0;                               // level number, root is level 0

    while (!queueEmpty())                        // while there are nodes to visit
    {
        int nodesInLevel = 0;                    // count how many nodes are on this level
        for (QNode* q = qFront; q != NULL; q = q->next)
            nodesInLevel++;

        cout << "Level " << level << ": ";       // label for this level
        for (int i = 0; i < nodesInLevel; i++)   // visit every node of this level
        {
            Node* current = dequeue();           // take the next node
            cout << current->data << " ";        // print it

            if (current->left != NULL)           // its children belong to the next level
                enqueue(current->left);
            if (current->right != NULL)
                enqueue(current->right);
        }
        cout << endl;                            // new line after each level
        level++;                                 // go to the next level
    }
}

void deleteTree(Node* node)
{
    if (node == NULL) return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

int main()                                       // program starts running from here
{
    Node* root = NULL;                           // the tree starts empty
    int n, value;

    cout << "How many values do you want to insert in the AVL tree? ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "Enter value " << i + 1 << ": ";
        cin >> value;
        root = insert(root, value);              // insert and keep the tree balanced
    }

    cout << "\nLevel Order Traversal of AVL Tree:" << endl;
    levelOrder(root);                            // print level by level

    deleteTree(root);                            // free the memory
    return 0;                                    // tell the system the program ended fine
}
