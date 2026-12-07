// Lab 5 - Task 2
// Infix to Postfix conversion using a dynamic (linked list) stack
// Example: a+b*c  ->  abc*+     (a+b)*c  ->  ab+c*

#include <iostream>                              // needed for cin and cout
#include <string>                                // needed for string
using namespace std;                             // so we don't have to write std:: every time

struct Node                                      // one item of the stack
{
    char data;                                   // the operator or bracket stored
    Node* next;                                  // the item below it
};

Node* top = NULL;                                // top of the stack, NULL means empty

void push(char c)                                // puts a character on top of the stack
{
    Node* newNode = new Node;                    // make a new node
    newNode->data = c;                           // store the character
    newNode->next = top;                         // it sits on the old top
    top = newNode;                               // it becomes the new top
}

char pop()                                       // removes and returns the top character
{
    if (top == NULL)                             // stack is empty
        return '\0';                             // return an empty character
    Node* temp = top;                            // remember the top node
    char c = temp->data;                         // save its value
    top = top->next;                             // move top down
    delete temp;                                 // free the memory
    return c;                                    // give back the character
}

char peek()                                      // looks at the top without removing it
{
    if (top == NULL)                             // stack is empty
        return '\0';                             // return an empty character
    return top->data;                            // the top value
}

bool isEmpty()                                   // true when the stack is empty
{
    return top == NULL;                          // empty if top is NULL
}

int precedence(char op)                          // how strong an operator is
{
    if (op == '^') return 3;                     // power is the strongest
    if (op == '*' || op == '/' || op == '%') return 2; // multiply, divide, modulus
    if (op == '+' || op == '-') return 1;        // add and subtract are the weakest
    return 0;                                    // not an operator (for example '(')
}

bool isOperand(char c)                           // letters and digits are operands
{
    return (c >= 'a' && c <= 'z') ||             // small letters
           (c >= 'A' && c <= 'Z') ||             // capital letters
           (c >= '0' && c <= '9');               // digits
}

string infixToPostfix(string infix)              // the conversion algorithm
{
    string postfix = "";                         // the answer is built here

    for (int i = 0; i < (int)infix.length(); i++) // read the infix expression left to right
    {
        char c = infix[i];                       // current character

        if (c == ' ')                            // skip spaces
            continue;
        else if (isOperand(c))                   // operand goes straight to the output
            postfix += c;
        else if (c == '(')                       // opening bracket is always pushed
            push(c);
        else if (c == ')')                       // closing bracket
        {
            while (!isEmpty() && peek() != '(')  // pop until the matching '('
                postfix += pop();                // move the operators to the output
            pop();                               // throw away the '('
        }
        else                                     // an operator
        {
            // pop operators that are stronger, or equally strong (left to right),
            // but '^' is right to left so it does not pop another '^'
            while (!isEmpty() && peek() != '(' &&
                   (precedence(peek()) > precedence(c) ||
                   (precedence(peek()) == precedence(c) && c != '^')))
            {
                postfix += pop();                // move it to the output
            }
            push(c);                             // now push the new operator
        }
    }

    while (!isEmpty())                           // whatever is left in the stack
        postfix += pop();                        // goes to the output

    return postfix;                              // the finished postfix expression
}

int main()                                       // program starts running from here
{
    string infix;                                // expression typed by the user
    char again = 'y';                            // lets the user test many inputs

    while (again == 'y' || again == 'Y')         // keep testing until the user says no
    {
        cout << "Enter an infix expression: ";   // ask for the expression
        getline(cin, infix);                     // read the whole line

        cout << "Postfix: " << infixToPostfix(infix) << endl; // show the result

        cout << "Test another expression? (y/n): "; // ask to continue
        cin >> again;                            // read the answer
        cin.ignore();                            // remove the leftover Enter key
    }

    return 0;                                    // tell the system the program ended fine
}
