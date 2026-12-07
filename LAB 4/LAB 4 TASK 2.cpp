// Lab 4 - Task 2
// Josephus problem using a circular linked list
// n people stand in a circle. Starting from person 1, every k-th person is removed
// until only one person is left. That last person is the survivor.

#include <iostream>                              // needed for cin and cout
using namespace std;                             // so we don't have to write std:: every time

struct Node                                      // one person in the circle
{
    int data;                                    // the person's number
    Node* next;                                  // the person standing next to them
};

Node* last = NULL;                               // last node, last->next is the first person

void insertAtEnd(int value)                      // adds a person at the end of the circle
{
    Node* newNode = new Node;                    // make a new node
    newNode->data = value;                       // store the person's number

    if (last == NULL)                            // circle is empty
    {
        newNode->next = newNode;                 // only one person, points to itself
        last = newNode;                          // first and last
        return;                                  // done
    }

    newNode->next = last->next;                  // new person points to the first person
    last->next = newNode;                        // old last points to new person
    last = newNode;                              // new person is now last
}

void display()                                   // prints everyone in the circle
{
    if (last == NULL)                            // nobody in the circle
    {
        cout << "Circle is empty" << endl;       // tell the user
        return;                                  // stop
    }
    Node* temp = last->next;                     // start at the first person
    do
    {
        cout << temp->data << " ";               // print the person
        temp = temp->next;                       // move to the next one
    } while (temp != last->next);                // stop after one full round
    cout << endl;                                // new line
}

int josephus(int k)                              // removes every k-th person, returns the survivor
{
    Node* prev = last;                           // the person just before the current one
    Node* current = last->next;                  // counting starts from person 1

    cout << "Order of elimination: ";            // label

    while (current->next != current)             // keep going while more than one person is left
    {
        for (int count = 1; count < k; count++)  // move forward k-1 times
        {
            prev = current;                      // prev follows current
            current = current->next;             // current moves to the next person
        }

        cout << current->data << " ";            // this person is eliminated
        prev->next = current->next;              // take them out of the circle
        if (current == last)                     // if we removed the last node
            last = prev;                         // fix the last pointer
        delete current;                          // free the memory
        current = prev->next;                    // counting starts again from the next person
    }

    cout << endl;                                // new line after the elimination order
    last = current;                              // only one node left
    return current->data;                        // the survivor's number
}

int main()                                       // program starts running from here
{
    int n, k;                                    // number of people and the step count

    cout << "Enter number of people (n): ";      // ask for n
    cin >> n;                                    // read n
    cout << "Enter step count (k): ";            // ask for k
    cin >> k;                                    // read k

    if (n <= 0 || k <= 0)                        // both must be positive
    {
        cout << "n and k must be greater than 0" << endl; // explain the problem
        return 0;                                // end the program
    }

    for (int i = 1; i <= n; i++)                 // people are numbered 1 to n
        insertAtEnd(i);                          // put each person in the circle

    cout << "People in the circle: ";            // label
    display();                                   // show the circle

    int survivor = josephus(k);                  // run the Josephus elimination
    cout << "The survivor is person number " << survivor << endl; // show the answer

    delete last;                                 // free the last remaining node
    return 0;                                    // tell the system the program ended fine
}
