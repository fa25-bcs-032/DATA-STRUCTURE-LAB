// Lab 5 - Task 1
// Check whether a string of brackets is balanced using a stack.
// Two rules (as given in the lab manual):
//   1. Every opening bracket must be closed by the same type, in the right order.
//   2. Priority must be kept: [ ] is the highest, then { }, then ( ).
//      A bracket can only contain brackets of the same or lower priority.
//      So [{( )}] is Balanced, but {[( )]} is NOT, because [ ] is inside { }.

#include <iostream>                              // needed for cin and cout
#include <string>                                // needed for string
using namespace std;                             // so we don't have to write std:: every time

struct Node                                      // one item of the stack
{
    char data;                                   // the bracket stored
    Node* next;                                  // the item below it
};

Node* top = NULL;                                // top of the stack, NULL means empty

void push(char c)                                // puts a bracket on top of the stack
{
    Node* newNode = new Node;                    // make a new node
    newNode->data = c;                           // store the bracket
    newNode->next = top;                         // it sits on the old top
    top = newNode;                               // it becomes the new top
}

char pop()                                       // removes and returns the top bracket
{
    if (top == NULL)                             // nothing to pop
        return '\0';                             // return an empty character
    Node* temp = top;                            // remember the top node
    char c = temp->data;                         // save its value
    top = top->next;                             // move top down one item
    delete temp;                                 // free the memory
    return c;                                    // give back the bracket
}

bool isEmpty()                                   // true when the stack has nothing in it
{
    return top == NULL;                          // empty if top is NULL
}

void clearStack()                                // removes everything left in the stack
{
    while (!isEmpty())                           // while there is something
        pop();                                   // pop it
}

int priority(char c)                             // bigger number = higher priority
{
    if (c == '[' || c == ']') return 3;          // square brackets are the highest
    if (c == '{' || c == '}') return 2;          // curly brackets are in the middle
    if (c == '(' || c == ')') return 1;          // round brackets are the lowest
    return 0;                                    // not a bracket
}

bool isMatchingPair(char open, char close)       // checks that the closing bracket fits the opening one
{
    return (open == '(' && close == ')') ||      // round pair
           (open == '{' && close == '}') ||      // curly pair
           (open == '[' && close == ']');        // square pair
}

bool isBalanced(string s)                        // the main check
{
    for (int i = 0; i < (int)s.length(); i++)    // look at every character
    {
        char c = s[i];                           // current character

        if (c == '(' || c == '{' || c == '[')    // an opening bracket
        {
            if (!isEmpty() && priority(c) > priority(top->data)) // higher bracket inside a lower one
            {
                clearStack();                    // clean up before leaving
                return false;                    // priority is broken
            }
            push(c);                             // remember it
        }
        else if (c == ')' || c == '}' || c == ']') // a closing bracket
        {
            if (isEmpty())                       // nothing was opened
                return false;                    // not balanced
            char open = pop();                   // last bracket that was opened
            if (!isMatchingPair(open, c))        // wrong type of bracket
            {
                clearStack();                    // clean up before leaving
                return false;                    // not balanced
            }
        }
        // spaces and other characters are ignored
    }

    bool result = isEmpty();                     // balanced only if nothing is left open
    clearStack();                                // clean up
    return result;                               // give back the answer
}

int main()                                       // program starts running from here
{
    string input;                                // the bracket string typed by the user

    cout << "Enter a string of brackets: ";      // ask for the input
    getline(cin, input);                         // read the whole line, spaces included

    if (isBalanced(input))                       // run the check
        cout << input << " is Balanced" << endl; // good result
    else
        cout << input << " is NOT Balanced" << endl; // bad result

    return 0;                                    // tell the system the program ended fine
}
