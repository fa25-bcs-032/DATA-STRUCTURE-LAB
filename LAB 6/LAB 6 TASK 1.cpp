// Lab 6 - Task 1
// Dynamic Queue (linked list implementation) with the same methods as Activity 1:
// is_empty, is_full, enqueue, dequeue, display

#include <iostream>                              // needed for cin and cout
using namespace std;                             // so we don't have to write std:: every time

struct Node                                      // one item of the queue
{
    int data;                                    // the value stored
    Node* next;                                  // the item behind it
};

class Que                                        // linked queue
{
public:
    Node* front;                                 // first item, removed by dequeue
    Node* rear;                                  // last item, new items join here

    Que()                                        // constructor
    {
        front = NULL;                            // queue starts empty
        rear = NULL;                             // so both pointers are NULL
    }

    bool is_empty()                              // true when there is nothing in the queue
    {
        return front == NULL;                    // empty if front is NULL
    }

    bool is_full()                               // a linked queue is only full when memory runs out
    {
        Node* test = new (nothrow) Node;         // try to get memory for one node
        if (test == NULL)                        // could not get memory
            return true;                         // the queue is full
        delete test;                             // give the memory back
        return false;                            // not full
    }

    void enqueue(int x)                          // adds x at the rear
    {
        if (is_full())                           // no memory left
        {
            cout << "No space" << endl;          // tell the user
            return;                              // stop
        }
        Node* newNode = new Node;                // make a new node
        newNode->data = x;                       // store the value
        newNode->next = NULL;                    // nothing behind it yet

        if (is_empty())                          // first item in the queue
            front = rear = newNode;              // it is both front and rear
        else
        {
            rear->next = newNode;                // old rear points to the new node
            rear = newNode;                      // new node becomes the rear
        }
    }

    int dequeue()                                // removes and returns the front value
    {
        if (is_empty())                          // nothing to remove
        {
            cout << "Queue is already empty" << endl; // tell the user
            return -1;                           // -1 means nothing was removed
        }
        Node* temp = front;                      // remember the front node
        int x = temp->data;                      // save its value
        front = front->next;                     // the next node becomes front
        if (front == NULL)                       // the queue became empty
            rear = NULL;                         // so rear must be NULL too
        delete temp;                             // free the memory
        return x;                                // give back the value
    }

    void display()                               // prints the queue from front to rear
    {
        if (is_empty())                          // nothing to show
        {
            cout << "Queue is empty...." << endl; // tell the user
            return;                              // stop
        }
        cout << "Queue (front -> rear): ";       // label
        for (Node* t = front; t != NULL; t = t->next) // walk from front to rear
            cout << t->data << " ";              // print each value
        cout << endl;                            // new line
    }

    ~Que()                                       // destructor, frees all nodes
    {
        while (!is_empty())                      // while there are nodes
            dequeue();                           // remove them
    }
};

int main()                                       // program starts running from here
{
    Que q;                                       // our queue
    int choice, value;                           // menu choice and value

    do
    {
        cout << "\n1. Enqueue\n2. Dequeue\n3. Display\n4. Is Empty?\n0. Exit\n"; // menu
        cout << "Enter choice: ";                // ask for a choice
        cin >> choice;                           // read it

        switch (choice)
        {
        case 1:
            cout << "Enter value: ";             // ask for the value
            cin >> value;                        // read it
            q.enqueue(value);                    // add it
            break;
        case 2:
            value = q.dequeue();                 // remove from the front
            if (value != -1)                     // something was removed
                cout << "Dequeued: " << value << endl;
            break;
        case 3:
            q.display();                         // show the queue
            break;
        case 4:
            cout << (q.is_empty() ? "Queue is empty" : "Queue is not empty") << endl;
            break;
        case 0:
            cout << "Goodbye" << endl;           // leaving the program
            break;
        default:
            cout << "Invalid choice" << endl;    // wrong number
        }
    } while (choice != 0);                       // repeat until 0

    return 0;                                    // tell the system the program ended fine
}
