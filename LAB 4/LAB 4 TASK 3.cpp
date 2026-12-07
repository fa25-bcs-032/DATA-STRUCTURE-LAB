// Lab 4 - Task 3
// Delete all even positioned nodes (2nd, 4th, 6th ...) from a circular linked list.
// The last node is also deleted if its position is even.

#include <iostream>                              // needed for cin and cout
using namespace std;                             // so we don't have to write std:: every time

struct Node                                      // one box of the circular linked list
{
    int data;                                    // the value stored in this node
    Node* next;                                  // points to the next node
};

Node* last = NULL;                               // last node, last->next is the first node

void insertAtEnd(int value)                      // adds a new node at the end
{
    Node* newNode = new Node;                    // make a new node
    newNode->data = value;                       // store the value

    if (last == NULL)                            // list is empty
    {
        newNode->next = newNode;                 // single node points to itself
        last = newNode;                          // it is first and last
        return;                                  // done
    }

    newNode->next = last->next;                  // new node points to the first node
    last->next = newNode;                        // old last points to the new node
    last = newNode;                              // new node becomes last
}

void display()                                   // prints the list once around
{
    if (last == NULL)                            // nothing to print
    {
        cout << "List is empty" << endl;         // tell the user
        return;                                  // stop
    }
    Node* temp = last->next;                     // start from the first node
    do
    {
        cout << temp->data << " ";               // print the value
        temp = temp->next;                       // go to the next node
    } while (temp != last->next);                // stop after one full round
    cout << endl;                                // new line
}

void deleteEvenPositions()                       // removes nodes at positions 2, 4, 6 ...
{
    if (last == NULL || last->next == last)      // empty list or only one node (position 1)
        return;                                  // nothing to delete

    Node* first = last->next;                    // position 1, never deleted
    Node* oddNode = first;                       // walks over the odd positions (1, 3, 5 ...)

    while (true)                                 // stop from inside the loop
    {
        Node* evenNode = oddNode->next;          // the node right after an odd node is even
        if (evenNode == first)                   // we came back around, no more even nodes
            break;                               // stop

        oddNode->next = evenNode->next;          // skip over the even node
        if (evenNode == last)                    // the even node was the last node
            last = oddNode;                      // the odd node before it is now last
        delete evenNode;                         // free the memory

        if (oddNode->next == first)              // nothing left after this odd node
            break;                               // stop
        oddNode = oddNode->next;                 // move to the next odd positioned node
    }
}

int main()                                       // program starts running from here
{
    int n, value;                                // size of the list and each value

    cout << "How many values do you want to enter? "; // ask for the size
    cin >> n;                                    // read the size

    for (int i = 0; i < n; i++)                  // once for every value
    {
        cout << "Enter value " << i + 1 << ": "; // ask for the value
        cin >> value;                            // read it
        insertAtEnd(value);                      // add it to the list
    }

    cout << "Original list: ";                   // label
    display();                                   // show the list

    deleteEvenPositions();                       // remove nodes at even positions

    cout << "After deleting even positions: ";   // label
    display();                                   // show the result

    return 0;                                    // tell the system the program ended fine
}
