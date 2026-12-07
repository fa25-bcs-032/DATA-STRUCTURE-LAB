// Lab 5 - Task 3
// Evaluate a postfix expression using a dynamic (linked list) stack.
// Variables (letters) are allowed; the program asks the user for their values.
// Example: ab+c*  with a=2, b=3, c=4  ->  (2+3)*4 = 20

#include <iostream>                              // needed for cin and cout
#include <string>                                // needed for string
#include <cmath>                                 // needed for pow()
using namespace std;                             // so we don't have to write std:: every time

struct Node                                      // one item of the stack
{
    double data;                                 // a number stored in the stack
    Node* next;                                  // the item below it
};

Node* top = NULL;                                // top of the stack, NULL means empty

void push(double value)                          // puts a number on top of the stack
{
    Node* newNode = new Node;                    // make a new node
    newNode->data = value;                       // store the number
    newNode->next = top;                         // it sits on the old top
    top = newNode;                               // it becomes the new top
}

double pop()                                     // removes and returns the top number
{
    Node* temp = top;                            // remember the top node
    double value = temp->data;                   // save its value
    top = top->next;                             // move top down
    delete temp;                                 // free the memory
    return value;                                // give back the number
}

bool isEmpty()                                   // true when the stack is empty
{
    return top == NULL;                          // empty if top is NULL
}

int stackSize()                                  // counts how many numbers are in the stack
{
    int count = 0;                               // start at zero
    for (Node* t = top; t != NULL; t = t->next)  // walk down the stack
        count++;                                 // one more item
    return count;                                // the total
}

bool isLetter(char c)                            // true for a to z and A to Z
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool isDigit(char c)                             // true for 0 to 9
{
    return c >= '0' && c <= '9';
}

int main()                                       // program starts running from here
{
    string postfix;                              // the postfix expression
    double values[128];                          // value of each variable, indexed by the letter
    bool asked[128] = {false};                   // remembers which letters we already asked about

    cout << "Enter a postfix expression (e.g. ab+c*): "; // ask for the expression
    getline(cin, postfix);                       // read the whole line

    for (int i = 0; i < (int)postfix.length(); i++) // first ask the value of every variable once
    {
        char c = postfix[i];                     // current character
        if (isLetter(c) && !asked[(int)c])       // a new variable
        {
            cout << "Enter value of " << c << ": "; // ask for its value
            cin >> values[(int)c];               // read it
            asked[(int)c] = true;                // don't ask again
        }
    }

    for (int i = 0; i < (int)postfix.length(); i++) // now evaluate left to right
    {
        char c = postfix[i];                     // current character

        if (c == ' ')                            // ignore spaces
            continue;
        else if (isLetter(c))                    // a variable
            push(values[(int)c]);                // push its value
        else if (isDigit(c))                     // a single digit number
            push(c - '0');                       // push it as a number
        else                                     // an operator
        {
            if (stackSize() < 2)                 // an operator needs two numbers
            {
                cout << "Invalid postfix expression" << endl; // tell the user
                return 0;                        // stop
            }
            double b = pop();                    // second operand (it was pushed last)
            double a = pop();                    // first operand
            double result;                       // answer of this step

            switch (c)                           // do the right operation
            {
            case '+': result = a + b; break;     // add
            case '-': result = a - b; break;     // subtract
            case '*': result = a * b; break;     // multiply
            case '/':                            // divide
                if (b == 0)                      // cannot divide by zero
                {
                    cout << "Error: division by zero" << endl;
                    return 0;
                }
                result = a / b;
                break;
            case '^': result = pow(a, b); break; // power
            default:
                cout << "Unknown operator " << c << endl; // not supported
                return 0;
            }
            push(result);                        // put the answer back on the stack
        }
    }

    if (stackSize() != 1)                        // exactly one number must be left
    {
        cout << "Invalid postfix expression" << endl; // tell the user
        return 0;                                // stop
    }

    cout << "Result = " << pop() << endl;        // the final answer
    return 0;                                    // tell the system the program ended fine
}
