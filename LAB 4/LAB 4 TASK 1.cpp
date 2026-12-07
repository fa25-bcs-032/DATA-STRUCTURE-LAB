// Lab 4 - Task 1
// Delete all nodes that have an even (or odd) value from a circular linked list

#include <iostream>                              // needed for cin and cout
using namespace std;                             // so we don't have to write std:: every time

struct Node                                      // one box of the circular linked list
{
    int data;                                    // the value stored in this node
    Node* next;                                  // points to the next node (last node points back to first)
};

Node* last = NULL;                               // pointer to the last node, last->next is the first node

void insertAtEnd(int value)                      // adds a new node at the end of the circular list
{
    Node* newNode = new Node;                    // make a new node in memory
    newNode->data = value;                       // put the value inside it

    if (last == NULL)                            // if the list is empty
    {
        newNode->next = newNode;                 // a single node points to itself
        last = newNode;                          // it is the first and the last node
        return;                                  // nothing else to do
    }

    newNode->next = last->next;                  // new node points to the first node
    last->next = newNode;                        // old last node now points to the new node
    last = newNode;                              // the new node becomes the last node
}

void display()                                   // prints the whole circular list once
{
    if (last == NULL)                            // nothing to print
    {
        cout << "List is empty" << endl;         // tell the user
        return;                                  // stop here
    }

    Node* temp = last->next;                     // start from the first node
    do                                           // do-while so the first node is printed too
    {
        cout << temp->data << " ";               // print the current value
        temp = temp->next;                       // move to the next node
    } while (temp != last->next);                // stop when we are back at the first node
    cout << endl;                                // new line at the end
}

bool shouldDelete(int value, int choice)         // tells if a value must be removed
{
    if (choice == 1)                             // user wants to delete even values
        return value % 2 == 0;                   // true for even numbers
    else                                         // user wants to delete odd values
        return value % 2 != 0;                   // true for odd numbers
}

void deleteEvenOrOdd(int choice)                 // removes every node whose value matches the choice
{
    if (last == NULL)                            // empty list, nothing to delete
        return;                                  // stop here

    Node* prev = last;                           // node just before current
    Node* current = last->next;                  // start from the first node
    int count = 0;                               // how many nodes are in the list

    Node* temp = last->next;                     // count the nodes first
    do
    {
        count++;                                 // one more node
        temp = temp->next;                       // move on
    } while (temp != last->next);                // until we are back at the start

    for (int i = 0; i < count; i++)              // visit every node exactly once
    {
        if (shouldDelete(current->data, choice)) // this node has to go
        {
            if (current == prev)                 // it is the only node left in the list
            {
                delete current;                  // free its memory
                last = NULL;                     // the list is now empty
                return;                          // nothing more to check
            }

            prev->next = current->next;          // skip over the current node
            if (current == last)                 // we are deleting the last node
                last = prev;                     // the node before it becomes last
            Node* toDelete = current;            // remember the node to free
            current = current->next;             // move to the next node
            delete toDelete;                     // free the memory
        }
        else                                     // keep this node
        {
            prev = current;                      // prev moves forward
            current = current->next;             // current moves forward
        }
    }
}

int main()                                       // program starts running from here
{
    int n, value, choice;                        // size, each value, and the user's choice

    cout << "How many values do you want to enter? "; // ask for the size of the list
    cin >> n;                                    // read the size

    for (int i = 0; i < n; i++)                  // repeat once for every value
    {
        cout << "Enter value " << i + 1 << ": "; // ask for the next value
        cin >> value;                            // read it
        insertAtEnd(value);                      // add it to the circular list
    }

    cout << "Original list: ";                   // label
    display();                                   // show the list

    cout << "Press 1 to delete EVEN values, 2 to delete ODD values: "; // ask what to remove
    cin >> choice;                               // read the choice

    deleteEvenOrOdd(choice);                     // remove the matching nodes

    cout << "List after deletion: ";             // label
    display();                                   // show what is left

    return 0;                                    // tell the system the program ended fine
}
