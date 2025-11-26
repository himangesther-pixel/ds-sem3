/* Created By - ANSH SINGH */
#include <iostream>
using namespace std;

template <class T>
struct Node
{
    T data;
    Node<T> *left;
    Node<T> *right;
    int height;
};

template <class T>
class AVL
{
private:
    Node<T> *root;

    int height(Node<T> *n)
    {
        if (n == nullptr)
            return -1;
        return n->height;
    }

    int getBalance(Node<T> *n)
    {
        if (n == nullptr)
            return 0;
        return height(n->left) - height(n->right);
    }

    Node<T> *newNode(T key)
    {
        Node<T> *node = new Node<T>();
        node->data = key;
        node->left = nullptr;
        node->right = nullptr;
        node->height = 0;
        return node;
    }

    Node<T> *rightRotate(Node<T> *y)
    {
        Node<T> *x = y->left;
        Node<T> *T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = max(height(y->left), height(y->right)) + 1;
        x->height = max(height(x->left), height(x->right)) + 1;

        return x;
    }

    Node<T> *leftRotate(Node<T> *x)
    {
        Node<T> *y = x->right;
        Node<T> *T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = max(height(x->left), height(x->right)) + 1;
        y->height = max(height(y->left), height(y->right)) + 1;

        return y;
    }

    Node<T> *insertNode(Node<T> *node, T key)
    {
        if (node == nullptr)
            return newNode(key);

        if (key < node->data)
            node->left = insertNode(node->left, key);
        else if (key > node->data)
            node->right = insertNode(node->right, key);
        else
            return node;

        node->height = max(height(node->left), height(node->right)) + 1;

        int balance = getBalance(node);

        if (balance > 1 && key < node->left->data)
            return rightRotate(node);

        if (balance < -1 && key > node->right->data)
            return leftRotate(node);

        if (balance > 1 && key > node->left->data)
        {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        if (balance < -1 && key < node->right->data)
        {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    bool searchNode(Node<T> *node, T key)
    {
        if (node == nullptr)
            return false;
        if (node->data == key)
            return true;
        if (key < node->data)
            return searchNode(node->left, key);
        return searchNode(node->right, key);
    }

public:
    AVL()
    {
        root = nullptr;
    }

    void insert(T key)
    {
        root = insertNode(root, key);
        cout << "Inserted Node<" << key << ">" << endl;
    }

    bool search(T key)
    {
        if (searchNode(root, key))
            cout << "Node<" << key << "> found in AVL Tree" << endl;
        else
            cout << "Node<" << key << "> not found" << endl;
        return true;
    }
};

int main()
{
    AVL<int> avl;
    int choice, element;
    do
    {
        cout << "\n1 - Insert an element x" << endl;
        cout << "2 - Search an element x" << endl;
        cout << "3 - Exit" << endl;
        cout << "Enter your choice : ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter element to insert : ";
            cin >> element;
            avl.insert(element);
            break;

        case 2:
            cout << "Enter element to search : ";
            cin >> element;
            avl.search(element);
            break;

        case 3:
            cout << "Exiting..." << endl;
            break;

        default:
            cout << "Invalid Choice!" << endl;
        }

    } while (choice != 3);

    return 0;
}
