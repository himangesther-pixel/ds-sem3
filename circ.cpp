/*Created By - ANSH SINGH */
#include <iostream>
#include <string>
using namespace std;

struct Node {
    int data;
    Node *next;
};

class Practical5 {
private:
    Node *head;

public:
    Node *flag = new Node();

    Practical5() {
        head = NULL;
    }

    // (i) Insert an element x at the front
    void insertAtBeginning(int newElement) {
        Node *newNode = new Node();
        newNode->data = newElement;
        newNode->next = NULL;

        if (head == NULL) {
            head = newNode;
            newNode->next = head;
        } else {
            Node *temp = head;
            while (temp->next != head) {
                temp = temp->next;
            }
            temp->next = newNode;
            newNode->next = head;
            head = newNode;
        }
    }

    // (ii) Insert x after y
    void insertAfterElement(int elementX, int elementY) {
        Node *result = search(elementY);
        if (result == flag) {
            cout << "Element " << elementY << " is not found. Cannot insert " << elementX << endl;
        } else {
            Node *elemX = new Node();
            elemX->data = elementX;
            elemX->next = result->next;
            result->next = elemX;
        }
    }

    // (vi) Remove x from list
    void deleteElement(int x) {
        Node *result = search(x);
        if (result == flag) {
            cout << "Element " << x << " is not found in the list" << endl;
        } else {
            if (head == result) {
                Node *temp = result;
                while (temp->next != head) {
                    temp = temp->next;
                }
                if (head == head->next) {
                    head = NULL;
                } else {
                    head = result->next;
                    temp->next = head;
                }
                free(result);
            } else {
                Node *temp = head;
                while (temp->next != result) {
                    temp = temp->next;
                }
                temp->next = result->next;
                free(result);
            }
        }
    }

    // (vii) Search element x
    Node *search(int x) {
        Node *temp = head;
        int pos = -1;
        if (temp != NULL) {
            while (true) {
                pos++;
                if (temp->data == x) {
                    flag->data = pos;
                    return temp;
                }
                temp = temp->next;
                if (temp == head) {
                    break;
                }
            }
        }
        return flag;
    }

    void runSearch(int x) {
        Node *result = search(x);
        if (result == flag) {
            cout << "Element " << x << " is not found in the list" << endl;
        } else {
            cout << "Element " << x << " found at index " << flag->data << " at address " << result << endl;
        }
    }

    // Print List
    void printList() {
        Node *temp = head;
        if (temp != NULL) {
            cout << "The list contains: ";
            while (true) {
                cout << temp->data << " ";
                temp = temp->next;
                if (temp == head)
                    break;
            }
            cout << endl;
        } else {
            cout << "The list is empty.\n";
        }
    }
};

int main() {
    Practical5 LinkedList;
    int choice;

    cout << "\nEnter your choice" << endl;
    do {
        cout << "\n---- MENU ----\n";
        cout << "1 - Insert an element x at the beginning\n";
        cout << "2 - Insert x after y\n";
        cout << "3 - Remove an element x\n";
        cout << "4 - Search for an element x\n";
        cout << "5 - Print the list\n";
        cout << "6 - Exit\n";

        cin >> choice;

        switch (choice) {
        case 1: {
            int elem;
            cout << "Enter an element: ";
            cin >> elem;
            LinkedList.insertAtBeginning(elem);
            LinkedList.printList();
            break;
        }

        case 2: {
            int elemX, elemY;
            cout << "Enter x: ";
            cin >> elemX;
            cout << "Enter y (insert after): ";
            cin >> elemY;
            LinkedList.insertAfterElement(elemX, elemY);
            LinkedList.printList();
            break;
        }

        case 3: {
            int x;
            cout << "Enter x: ";
            cin >> x;
            LinkedList.deleteElement(x);
            LinkedList.printList();
            break;
        }

        case 4: {
            int elem;
            cout << "Enter element to search: ";
            cin >> elem;
            LinkedList.runSearch(elem);
            break;
        }

        case 5:
            LinkedList.printList();
            break;

        case 6:
            cout << "Exiting..." << endl;
            break;

        default:
            cout << "Wrong choice... Try again" << endl;
        }

    } while (choice != 6);

    return 0;
}
