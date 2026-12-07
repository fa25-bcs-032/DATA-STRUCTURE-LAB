// Lab Midterm (Group B) - Question 1
// Implement a Stack using exactly two Queues named q1 and q2.
//
// Idea (costly push):
//   q1 always keeps the elements in STACK order, the newest element at the FRONT.
//   push(x): 1. enqueue x into the empty q2
//            2. move every element of q1 into q2 (one by one, dequeue then enqueue)
//            3. swap q1 and q2, so q1 has the new order and q2 is empty again
//   pop() / top(): just dequeue / look at the front of q1, the newest element is there.
// This way the FIFO queues give LIFO behaviour: the last value pushed is always at the
// front of q1, so it is the first value to come out.

#include <iostream>                              // needed for cout
using namespace std;                             // so we don't have to write std:: every time

const int CAPACITY = 10;                         // the most values one queue can hold

class Queue                                      // circular array queue
{
    int arr[CAPACITY];                           // stores the values
    int frontIndex;                              // index of the front value
    int rearIndex;                               // index of the rear value
    int count;                                   // how many values are stored

public:
    Queue()                                      // constructor, queue starts empty
    {
        frontIndex = 0;
        rearIndex = -1;
        count = 0;
    }

    bool isEmpty() { return count == 0; }        // nothing stored
    bool isFull() { return count == CAPACITY; }  // no space left

    void enqueue(int x)                          // add at the rear
    {
        if (isFull())                            // check the full case
        {
            cout << "Queue is full" << endl;
            return;
        }
        rearIndex = (rearIndex + 1) % CAPACITY;  // move rear forward, wrap around at the end
        arr[rearIndex] = x;                      // store the value
        count++;                                 // one more value
    }

    int dequeue()                                // remove from the front
    {
        if (isEmpty())                           // check the empty case
        {
            cout << "Queue is empty" << endl;
            return -1;                           // -1 means nothing was removed
        }
        int x = arr[frontIndex];                 // value at the front
        frontIndex = (frontIndex + 1) % CAPACITY; // move front forward, wrap around
        count--;                                 // one less value
        return x;
    }

    int front()                                  // look at the front without removing it
    {
        if (isEmpty())
        {
            cout << "Queue is empty" << endl;
            return -1;
        }
        return arr[frontIndex];
    }

    void display()                               // prints front -> rear
    {
        cout << "[";
        for (int i = 0; i < count; i++)
        {
            cout << arr[(frontIndex + i) % CAPACITY];
            if (i < count - 1) cout << ", ";
        }
        cout << "]";
    }
};

class MyStack
{
    Queue q1, q2;                                // the two queues

public:
    void push(int x)
    {
        if (q1.isFull())                         // stack is full when q1 is full
        {
            cout << "Stack overflow, cannot push " << x << endl;
            return;
        }
        q2.enqueue(x);                           // step 1: new value goes into the empty q2
        while (!q1.isEmpty())                    // step 2: move all old values behind it
            q2.enqueue(q1.dequeue());

        Queue temp = q1;                         // step 3: swap q1 and q2
        q1 = q2;                                 // q1 now has newest value at the front
        q2 = temp;                               // q2 is empty again
    }

    int pop()
    {
        if (q1.isEmpty())                        // empty stack
        {
            cout << "Stack underflow" << endl;
            return -1;
        }
        return q1.dequeue();                     // newest value is at the front of q1
    }

    int top()
    {
        if (q1.isEmpty())                        // empty stack
        {
            cout << "Stack is empty" << endl;
            return -1;
        }
        return q1.front();                       // newest value, not removed
    }

    bool isEmpty()
    {
        return q1.isEmpty();                     // all values live in q1
    }

    void showState()                             // prints both queues (front -> rear)
    {
        cout << "   q1 = ";
        q1.display();
        cout << "   q2 = ";
        q2.display();
        cout << endl;
    }
};

int main()                                       // program starts running from here
{
    MyStack s;                                   // our stack

    cout << "Trace (queues shown front -> rear):" << endl;

    cout << "push(15)"; s.push(15); s.showState();
    cout << "push(25)"; s.push(25); s.showState();
    cout << "push(35)"; s.push(35); s.showState();
    cout << "pop()    -> " << s.pop(); s.showState();
    cout << "push(45)"; s.push(45); s.showState();
    cout << "top()    -> " << s.top(); s.showState();
    cout << "pop()    -> " << s.pop(); s.showState();

    cout << "\nisEmpty() -> " << (s.isEmpty() ? "true" : "false") << endl;

    cout << "\nEmpty-case check:" << endl;       // pop until empty, then one more
    cout << "pop() -> " << s.pop() << endl;
    cout << "pop() -> " << s.pop() << endl;
    cout << "pop() on empty stack -> ";
    cout << s.pop() << endl;
    cout << "isEmpty() -> " << (s.isEmpty() ? "true" : "false") << endl;

    return 0;                                    // tell the system the program ended fine
}
