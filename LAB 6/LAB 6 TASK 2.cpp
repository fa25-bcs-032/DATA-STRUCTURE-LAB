// Lab 6 - Task 2
// Deque (Double Ended Queue) using a doubly linked list.
// Items can be added and removed from both the front and the rear.

#include <iostream>                              // needed for cin and cout
using namespace std;                             // so we don't have to write std:: every time

struct Node                                      // one item of the deque
{
    int data;                                    // the value stored
    Node* next;                                  // item towards the rear
    Node* prev;                                  // item towards the front
};

class Deque
{
public:
    Node* front;                                 // first item
    Node* rear;                                  // last item

    Deque()                                      // constructor
    {
        front = rear = NULL;                     // starts empty
    }

    bool isEmpty()                               // true when the deque is empty
    {
        return front == NULL;                    // empty if front is NULL
    }

    void insertFront(int x)                      // adds x at the front
    {
        Node* newNode = new Node;                // make a new node
        newNode->data = x;                       // store the value
        newNode->prev = NULL;                    // nothing before it
        newNode->next = front;                   // the old front comes after it

        if (isEmpty())                           // first item
            rear = newNode;                      // it is also the rear
        else
            front->prev = newNode;               // old front points back to it
        front = newNode;                         // it becomes the front
    }

    void insertRear(int x)                       // adds x at the rear
    {
        Node* newNode = new Node;                // make a new node
        newNode->data = x;                       // store the value
        newNode->next = NULL;                    // nothing after it
        newNode->prev = rear;                    // the old rear comes before it

        if (isEmpty())                           // first item
            front = newNode;                     // it is also the front
        else
            rear->next = newNode;                // old rear points to it
        rear = newNode;                          // it becomes the rear
    }

    int deleteFront()                            // removes and returns the front value
    {
        if (isEmpty())                           // nothing to remove
        {
            cout << "Deque is empty" << endl;    // tell the user
            return -1;                           // -1 means nothing removed
        }
        Node* temp = front;                      // remember the front node
        int x = temp->data;                      // save its value
        front = front->next;                     // next node becomes front
        if (front == NULL)                       // deque became empty
            rear = NULL;                         // fix rear too
        else
            front->prev = NULL;                  // new front has nothing before it
        delete temp;                             // free the memory
        return x;                                // give back the value
    }

    int deleteRear()                             // removes and returns the rear value
    {
        if (isEmpty())                           // nothing to remove
        {
            cout << "Deque is empty" << endl;    // tell the user
            return -1;                           // -1 means nothing removed
        }
        Node* temp = rear;                       // remember the rear node
        int x = temp->data;                      // save its value
        rear = rear->prev;                       // previous node becomes rear
        if (rear == NULL)                        // deque became empty
            front = NULL;                        // fix front too
        else
            rear->next = NULL;                   // new rear has nothing after it
        delete temp;                             // free the memory
        return x;                                // give back the value
    }

    int getFront()                               // looks at the front value
    {
        if (isEmpty()) return -1;                // nothing there
        return front->data;                      // the front value
    }

    int getRear()                                // looks at the rear value
    {
        if (isEmpty()) return -1;                // nothing there
        return rear->data;                       // the rear value
    }

    void display()                               // prints from front to rear
    {
        if (isEmpty())                           // nothing to show
        {
            cout << "Deque is empty" << endl;    // tell the user
            return;                              // stop
        }
        cout << "Deque (front -> rear): ";       // label
        for (Node* t = front; t != NULL; t = t->next) // walk front to rear
            cout << t->data << " ";              // print each value
        cout << endl;                            // new line
    }

    ~Deque()                                     // destructor, frees all nodes
    {
        while (!isEmpty())                       // while there are nodes
            deleteFront();                       // remove them
    }
};

int main()                                       // program starts running from here
{
    Deque dq;                                    // our deque
    int choice, value;                           // menu choice and value

    do
    {
        cout << "\n1. Insert at Front\n2. Insert at Rear\n3. Delete from Front\n4. Delete from Rear\n"
             << "5. Show Front and Rear\n6. Display\n0. Exit\n"; // menu
        cout << "Enter choice: ";                // ask for a choice
        cin >> choice;                           // read it

        switch (choice)
        {
        case 1:
            cout << "Enter value: ";             // ask for the value
            cin >> value;
            dq.insertFront(value);               // add at the front
            break;
        case 2:
            cout << "Enter value: ";             // ask for the value
            cin >> value;
            dq.insertRear(value);                // add at the rear
            break;
        case 3:
            if (!dq.isEmpty())
                cout << "Deleted from front: " << dq.deleteFront() << endl;
            else
                cout << "Deque is empty" << endl;
            break;
        case 4:
            if (!dq.isEmpty())
                cout << "Deleted from rear: " << dq.deleteRear() << endl;
            else
                cout << "Deque is empty" << endl;
            break;
        case 5:
            if (dq.isEmpty())
                cout << "Deque is empty" << endl;
            else
                cout << "Front: " << dq.getFront() << "  Rear: " << dq.getRear() << endl;
            break;
        case 6:
            dq.display();                        // show the deque
            break;
        case 0:
            cout << "Goodbye" << endl;           // leaving
            break;
        default:
            cout << "Invalid choice" << endl;    // wrong number
        }
    } while (choice != 0);                       // repeat until 0

    return 0;                                    // tell the system the program ended fine
}
