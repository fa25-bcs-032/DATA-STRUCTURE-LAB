// Question 2 - Hash Table with Chaining
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
using namespace std;

const int SIZE = 7;

struct Node {
    int key;
    Node* next;
};

class HashTable {
    Node* table[SIZE];

    int hashFunction(int key) {
        return key % SIZE;
    }

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++)
            table[i] = NULL;
    }

    // new keys are added at the end of the chain
    void insertKey(int key) {
        int index = hashFunction(key);
        Node* n = new Node;
        n->key = key;
        n->next = NULL;

        if (table[index] == NULL) {
            table[index] = n;
            return;
        }
        Node* temp = table[index];
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = n;
    }

    bool searchKey(int key) {
        Node* temp = table[hashFunction(key)];
        while (temp != NULL) {
            if (temp->key == key)
                return true;
            temp = temp->next;
        }
        return false;
    }

    bool deleteKey(int key) {
        int index = hashFunction(key);
        Node* current = table[index];
        Node* previous = NULL;

        while (current != NULL && current->key != key) {
            previous = current;
            current = current->next;
        }
        if (current == NULL)
            return false;

        // if it is the first node, the head of the chain changes
        if (previous == NULL)
            table[index] = current->next;
        else
            previous->next = current->next;

        delete current;
        return true;
    }

    void display() {
        for (int i = 0; i < SIZE; i++) {
            cout << "[" << i << "] -> ";
            Node* temp = table[i];
            while (temp != NULL) {
                cout << temp->key << " -> ";
                temp = temp->next;
            }
            cout << "NULL" << endl;
        }
    }

    // called after every change so the file always matches the table
    void saveToFile() {
        ofstream file("terminal_data.txt");
        if (!file) {
            cout << "Could not save to terminal_data.txt" << endl;
            return;
        }
        for (int i = 0; i < SIZE; i++) {
            Node* temp = table[i];
            while (temp != NULL) {
                file << temp->key << endl;
                temp = temp->next;
            }
        }
        file.close();
        cout << "terminal_data.txt updated" << endl;
    }

    int getIndex(int key) {
        return hashFunction(key);
    }

    ~HashTable() {
        for (int i = 0; i < SIZE; i++) {
            while (table[i] != NULL) {
                Node* temp = table[i];
                table[i] = table[i]->next;
                delete temp;
            }
        }
    }
};

int readNumber(string message) {
    int n;
    cout << message;
    while (!(cin >> n)) {
        if (cin.eof())
            exit(0);
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please enter a number: ";
    }
    return n;
}

int main() {
    ifstream file("terminal_data.txt");
    if (!file) {
        cout << "Could not open terminal_data.txt" << endl;
        return 1;
    }

    HashTable h;
    int value;
    while (file >> value)
        h.insertKey(value);
    file.close();

    cout << "Hash table:" << endl;
    h.display();

    int choice = 0;
    while (choice != 6) {
        cout << "\n1. Display\n2. Search\n3. Add\n4. Delete\n5. Modify\n6. Exit" << endl;
        choice = readNumber("Enter choice: ");

        if (choice == 1) {
            h.display();
        }
        else if (choice == 2) {
            int key = readNumber("Key to search: ");
            if (key >= 0 && h.searchKey(key))
                cout << "Key " << key << " found at index " << h.getIndex(key) << endl;
            else
                cout << "Key " << key << " not found" << endl;
        }
        else if (choice == 3) {
            int key = readNumber("Key to add: ");
            // a negative key would give a negative index
            if (key < 0)
                cout << "Key cannot be negative" << endl;
            else if (h.searchKey(key))
                cout << "Key " << key << " already exists" << endl;
            else {
                h.insertKey(key);
                h.display();
                h.saveToFile();
            }
        }
        else if (choice == 4) {
            int key = readNumber("Key to delete: ");
            if (key >= 0 && h.deleteKey(key)) {
                cout << "Key " << key << " deleted from index " << h.getIndex(key) << endl;
                h.display();
                h.saveToFile();
            }
            else
                cout << "Key " << key << " not found" << endl;
        }
        else if (choice == 5) {
            // the new key can hash to another index,
            // so delete the old one and insert the new one
            int oldKey = readNumber("Key to modify: ");
            int newKey = readNumber("New key: ");
            if (oldKey < 0 || !h.searchKey(oldKey))
                cout << "Key " << oldKey << " not found" << endl;
            else if (newKey < 0)
                cout << "Key cannot be negative" << endl;
            else if (h.searchKey(newKey))
                cout << "Key " << newKey << " already exists" << endl;
            else {
                h.deleteKey(oldKey);
                h.insertKey(newKey);
                h.display();
                h.saveToFile();
            }
        }
        else if (choice != 6)
            cout << "Invalid choice" << endl;
    }
    return 0;
}
