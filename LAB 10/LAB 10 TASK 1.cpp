// Lab 10 - Task 1
// Hospital Registration System using a Priority Queue (array based Max Heap).
//   a. A struct Patient holds the patient's details.
//   b. The priority factor is the patient's condition:
//        4 = Critical, 3 = Serious, 2 = Fair, 1 = Normal
//   c. The heap is the same as Activity 1 & 2 (shiftUp, shiftDown, extractMax).
// Patients with the same condition are served first come, first served,
// using their registration number as a tie breaker.

#include <iostream>                              // needed for cin and cout
#include <string>                                // needed for string
using namespace std;                             // so we don't have to write std:: every time

struct Patient                                   // one registered patient
{
    int regNo;                                   // registration number, given in order of arrival
    string name;                                 // patient's name
    int age;                                     // patient's age
    string disease;                              // what the patient came in with
    int condition;                               // priority: 4 critical ... 1 normal
};

const int MAX = 50;                              // the most patients the heap can hold
Patient H[MAX];                                  // the heap array
int heapSize = -1;                                   // index of the last patient, -1 means empty
int nextRegNo = 1;                               // the next registration number to give

string conditionName(int c)                      // turns a priority number into a word
{
    if (c == 4) return "Critical";
    if (c == 3) return "Serious";
    if (c == 2) return "Fair";
    return "Normal";
}

bool higherPriority(Patient a, Patient b)        // true if patient a must be treated before b
{
    if (a.condition != b.condition)              // different conditions
        return a.condition > b.condition;        // worse condition goes first
    return a.regNo < b.regNo;                    // same condition: whoever came first
}

int parent(int i) { return (i - 1) / 2; }        // index of the parent
int leftChild(int i) { return 2 * i + 1; }       // index of the left child
int rightChild(int i) { return 2 * i + 2; }      // index of the right child

void shiftUp(int i)                              // moves a patient up until the heap is correct
{
    while (i > 0 && higherPriority(H[i], H[parent(i)])) // child is more urgent than parent
    {
        swap(H[parent(i)], H[i]);                // swap them
        i = parent(i);                           // keep checking from the parent's spot
    }
}

void shiftDown(int i)                            // moves a patient down until the heap is correct
{
    int maxIndex = i;                            // assume this spot is the most urgent

    int l = leftChild(i);
    if (l <= heapSize && higherPriority(H[l], H[maxIndex])) // left child more urgent
        maxIndex = l;

    int r = rightChild(i);
    if (r <= heapSize && higherPriority(H[r], H[maxIndex])) // right child more urgent
        maxIndex = r;

    if (i != maxIndex)                           // a child was more urgent
    {
        swap(H[i], H[maxIndex]);                 // swap with that child
        shiftDown(maxIndex);                     // keep going down
    }
}

void registerPatient()                           // enqueue: add a patient to the heap
{
    if (heapSize == MAX - 1)                         // heap is full
    {
        cout << "Registration is full, no more space" << endl;
        return;
    }

    Patient p;                                   // the new patient
    p.regNo = nextRegNo++;                       // give a registration number

    cout << "Enter patient name: ";
    cin.ignore();                                // remove the leftover Enter key
    getline(cin, p.name);                        // name can have spaces
    cout << "Enter age: ";
    cin >> p.age;
    cout << "Enter disease / problem: ";
    cin.ignore();
    getline(cin, p.disease);

    do                                           // keep asking until the condition is valid
    {
        cout << "Enter condition (4 = Critical, 3 = Serious, 2 = Fair, 1 = Normal): ";
        cin >> p.condition;
    } while (p.condition < 1 || p.condition > 4);

    heapSize = heapSize + 1;                             // one more patient
    H[heapSize] = p;                                 // put them at the end
    shiftUp(heapSize);                               // move them to the right place

    cout << "Patient registered with Reg No " << p.regNo << endl;
}

void treatNextPatient()                          // dequeue: the most urgent patient sees the doctor
{
    if (heapSize == -1)                              // nobody is waiting
    {
        cout << "No patients waiting" << endl;
        return;
    }

    Patient p = H[0];                            // the most urgent patient is at the root
    H[0] = H[heapSize];                              // move the last patient to the root
    heapSize = heapSize - 1;                             // one less patient
    shiftDown(0);                                // fix the heap

    cout << "Now treating: Reg No " << p.regNo << ", " << p.name
         << " (" << conditionName(p.condition) << ", " << p.disease << ")" << endl;
}

void showNextPatient()                           // peek at who is next without removing them
{
    if (heapSize == -1)
    {
        cout << "No patients waiting" << endl;
        return;
    }
    cout << "Next patient: Reg No " << H[0].regNo << ", " << H[0].name
         << " (" << conditionName(H[0].condition) << ")" << endl;
}

void displayAll()                                // shows all waiting patients in the order they will be treated
{
    if (heapSize == -1)
    {
        cout << "No patients waiting" << endl;
        return;
    }

    Patient copy[MAX];                           // copy so the real heap is not changed
    int n = heapSize + 1;                            // how many patients
    for (int i = 0; i < n; i++)
        copy[i] = H[i];

    for (int i = 0; i < n - 1; i++)              // simple selection sort by priority
        for (int j = i + 1; j < n; j++)
            if (higherPriority(copy[j], copy[i]))
                swap(copy[i], copy[j]);

    cout << "\nRegNo  Name                Age  Condition  Disease" << endl;
    for (int i = 0; i < n; i++)
    {
        cout << copy[i].regNo << "\t" << copy[i].name;
        for (int s = copy[i].name.length(); s < 20; s++) cout << " "; // line up the columns
        cout << copy[i].age << "   " << conditionName(copy[i].condition)
             << "\t" << copy[i].disease << endl;
    }
}

int main()                                       // program starts running from here
{
    int choice;                                  // menu choice

    do
    {
        cout << "\n===== Hospital Registration System =====" << endl;
        cout << "1. Register new patient" << endl;
        cout << "2. Treat next patient" << endl;
        cout << "3. Show next patient" << endl;
        cout << "4. Display waiting list" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1: registerPatient(); break;
        case 2: treatNextPatient(); break;
        case 3: showNextPatient(); break;
        case 4: displayAll(); break;
        case 0: cout << "Goodbye" << endl; break;
        default: cout << "Invalid choice" << endl;
        }
    } while (choice != 0);

    return 0;                                    // tell the system the program ended fine
}
