
#include <iostream>
#include <string>
using namespace std;

struct Node {
    int data;
    Node *next;
    Node *prev;
};

class Practical4 {
private:
    Node *head;

public:
    Practical4() {
        head = NULL;
    }

    void insertAtBeginning(int newElement) {
        Node *newNode = new Node();
        newNode->data = newElement;
        newNode->next = NULL;
        newNode->prev = NULL;

        if (head == NULL) {
            head = newNode;
        } else {
            head->prev = newNode;
            newNode->next = head;
            head = newNode;
        }
    }

    void insertAtEnd(int newElement) {
        Node *newNode = new Node();
        newNode->data = newElement;
        newNode->next = NULL;
        newNode->prev = NULL;

        if (head == NULL) {
            head = newNode;
        } else {
            Node *temp = head;
            while (temp->next != NULL) {
                temp = temp->next;
            }
            temp->next = newNode;
            newNode->prev = temp;
        }
    }

    void deleteAtBeginning() {
        if (head != NULL) {
            Node *temp = head;
            head = head->next;
            free(temp);

            if (head != NULL) {
                head->prev = NULL;
            }
        }
    }

    void deleteAtEnd() {
        if (head != NULL) {
            if (head->next == NULL) {
                head = NULL;
            } else {
                Node *temp = head;
                while (temp->next->next != NULL) {
                    temp = temp->next;
                }
                Node *lastNode = temp->next;
                temp->next = NULL;
                free(lastNode);
            }
        }
    }

    void printList() {
        Node *temp = head;
        if (temp != NULL) {
            cout << "The list contains : ";
            while (temp != NULL) {
                cout << temp->data << " ";
                temp = temp->next;
            }
            cout << endl;
        } else {
            cout << "The doubly linked list is EMPTY" << endl;
        }
    }
};

int main() {
    Practical4 LinkedList;
    int choice;

    cout << "\nEnter your choice" << endl;

    do {
        cout << "1 - Insert an element x at the beginning" << endl;
        cout << "2 - Insert an element x at the end" << endl;
        cout << "3 - Remove an element from the beginning" << endl;
        cout << "4 - Remove an element from the end" << endl;
        cout << "5 - Print the list" << endl;
        cout << "6 - Exit" << endl;

        cin >> choice;

        switch (choice) {
            case 1: {
                int elem;
                cout << "Enter an element : ";
                cin >> elem;
                LinkedList.insertAtBeginning(elem);
                cout << "Updated list : ";
                LinkedList.printList();
                break;
            }
            case 2: {
                int elem;
                cout << "Enter an element : ";
                cin >> elem;
                LinkedList.insertAtEnd(elem);
                cout << "Updated list : ";
                LinkedList.printList();
                break;
            }
            case 3: {
                LinkedList.deleteAtBeginning();
                cout << "Updated list : ";
                LinkedList.printList();
                break;
            }
            case 4: {
                LinkedList.deleteAtEnd();
                cout << "Updated list : ";
                LinkedList.printList();
                break;
            }
            case 5: {
                LinkedList.printList();
                break;
            }
            case 6: {
                cout << "Exiting..." << endl;
                break;
            }
            default:
                cout << "Wrong choice...\nTry again..." << endl;
        }

    } while (choice != 6);

    return 0;
}
