// Lab Midterm (Group B) - Question 3
// Singly linked list:
//   Part A - reverse the list in place using prev, curr and next (links are reversed, not data)
//   Part B - delete every second node (positions 2, 4, 6, ...)
// No STL list, no array copy and no second list is used.

#include <iostream>                              // needed for cout
#include <string>                                // needed for string and to_string
using namespace std;                             // so we don't have to write std:: every time

struct Node
{
    int data;                                    // the value stored
    Node* next;                                  // the next node
};

void insertEnd(Node*& head, int value)           // adds a new node at the end
{
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = nullptr;

    if (head == nullptr)                         // empty list
    {
        head = newNode;
        return;
    }
    Node* temp = head;
    while (temp->next != nullptr)                // go to the last node
        temp = temp->next;
    temp->next = newNode;                        // link the new node after it
}

void display(Node* head)                         // prints 10 -> 20 -> ... -> NULL
{
    if (head == nullptr)
    {
        cout << "List is empty (NULL)" << endl;
        return;
    }
    for (Node* t = head; t != nullptr; t = t->next)
        cout << t->data << " -> ";
    cout << "NULL" << endl;
}

string show(Node* p)                             // helper for the trace: value or NULL
{
    if (p == nullptr) return "NULL";
    return to_string(p->data);
}

void reverseList(Node*& head, bool trace)        // Part A
{
    Node* prev = nullptr;                        // the part already reversed
    Node* curr = head;                           // the node being reversed now
    Node* next = nullptr;                        // saves the rest of the list

    if (trace)
        cout << "Start      : prev = NULL, curr = " << show(curr) << ", next = NULL" << endl;

    int iteration = 1;
    while (curr != nullptr)                      // empty list skips the loop
    {
        next = curr->next;                       // 1. remember the rest of the list
        curr->next = prev;                       // 2. reverse this node's link
        prev = curr;                             // 3. prev moves forward
        curr = next;                             // 4. curr moves forward

        if (trace)
            cout << "Iteration " << iteration++ << ": prev = " << show(prev)
                 << ", curr = " << show(curr) << ", next = " << show(next) << endl;
    }
    head = prev;                                 // the old last node is the new head
}

void deleteAlternate(Node*& head)                // Part B
{
    if (head == nullptr)                         // empty list: nothing to do
        return;

    Node* curr = head;                           // node at an odd position (1, 3, 5 ...), kept
    while (curr != nullptr && curr->next != nullptr) // single node: loop does not run
    {
        Node* toDelete = curr->next;             // node at the even position
        curr->next = toDelete->next;             // skip over it
        delete toDelete;                         // free its memory
        curr = curr->next;                       // jump to the next odd positioned node
    }
}

void freeList(Node*& head)                       // memory cleanup
{
    while (head != nullptr)
    {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main()
{
    // ---------------- Part A ----------------
    cout << "===== Part A: Reverse in place =====" << endl;
    Node* head = nullptr;
    int a[] = {10, 20, 30, 40, 50};
    for (int i = 0; i < 5; i++)
        insertEnd(head, a[i]);

    cout << "Before: ";
    display(head);
    cout << "Pointer trace:" << endl;
    reverseList(head, true);
    cout << "After : ";
    display(head);
    freeList(head);

    Node* emptyList = nullptr;                   // empty list case
    reverseList(emptyList, false);
    cout << "Empty list reversed : ";
    display(emptyList);

    Node* single = nullptr;                      // single node case
    insertEnd(single, 99);
    reverseList(single, false);
    cout << "Single node reversed: ";
    display(single);
    freeList(single);

    // ---------------- Part B ----------------
    cout << "\n===== Part B: Delete every second node =====" << endl;
    Node* list = nullptr;
    int b[] = {10, 20, 30, 40, 50, 60};
    for (int i = 0; i < 6; i++)
        insertEnd(list, b[i]);

    cout << "Input : ";
    display(list);
    deleteAlternate(list);
    cout << "Output: ";
    display(list);
    freeList(list);

    Node* e = nullptr;                           // empty list case
    deleteAlternate(e);
    cout << "Empty list        : ";
    display(e);

    Node* one = nullptr;                         // single node case
    insertEnd(one, 7);
    deleteAlternate(one);
    cout << "Single node list  : ";
    display(one);
    freeList(one);

    Node* odd = nullptr;                         // odd number of nodes
    for (int i = 1; i <= 5; i++)
        insertEnd(odd, i);
    deleteAlternate(odd);
    cout << "1..5 after delete : ";
    display(odd);
    freeList(odd);

    return 0;
}
