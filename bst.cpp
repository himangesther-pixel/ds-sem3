
#include <iostream>
using namespace std;

template <class T>
struct Node
{
    T data;
    Node<T> *left, *right;
};

template <class T>
class BST
{
private:
    Node<T> *root;

public:
    BST()
    {
        root = nullptr;
    }

    void insert(T x)
    {
        Node<T> *newNode = new Node<T>();
        newNode->data = x;
        newNode->left = nullptr;
        newNode->right = nullptr;

        Node<T> *temp, *ptr = root;

        if (root == nullptr)
        {
            root = newNode;
        }
        else
        {
            while (ptr != nullptr)
            {
                temp = ptr;
                if (x >= ptr->data)
                    ptr = ptr->right;
                else
                    ptr = ptr->left;
            }
            if (x >= temp->data)
                temp->right = newNode;
            else
                temp->left = newNode;
        }
        cout << "Inserted Node <" << x << ">" << endl;
    }

    Node<T> *get_root()
    {
        return root;
    }

    void delc(Node<T> *&temp)
    {
        Node<T> *prev, *tmp = temp;
        if (temp->right == nullptr)
            temp = temp->left;
        else if (temp->left == nullptr)
            temp = temp->right;
        else
        {
            tmp = temp->left;
            prev = temp;
            while (tmp->right != nullptr)
            {
                prev = tmp;
                tmp = tmp->right;
            }
            temp->data = tmp->data;
            if (prev == temp)
                prev->left = tmp->left;
            else
                prev->right = tmp->left;
        }
        delete tmp;
    }

    void deleteNode(T el)
    {
        Node<T> *prev = nullptr, *ptr = root;

        while (ptr != nullptr && ptr->data != el)
        {
            prev = ptr;
            if (el > ptr->data)
                ptr = ptr->right;
            else
                ptr = ptr->left;
        }

        if (ptr == nullptr)
        {
            cout << "Node not found!" << endl;
        }
        else
        {
            if (ptr == root)
                delc(root);
            else if (prev->left == ptr)
                delc(prev->left);
            else
                delc(prev->right);

            cout << "Deleted Node <" << el << ">" << endl;
        }
    }

    void searchNode(T x)
    {
        Node<T> *ptr = root;
        while (ptr != nullptr)
        {
            if (x == ptr->data)
            {
                cout << "Element <" << x << "> found!" << endl;
                return;
            }
            else if (x > ptr->data)
                ptr = ptr->right;
            else
                ptr = ptr->left;
        }
        cout << "Element not found!" << endl;
    }

    void inorder(Node<T> *ptr)
    {
        if (ptr == nullptr) return;
        inorder(ptr->left);
        cout << ptr->data << " ";
        inorder(ptr->right);
    }

    void preorder(Node<T> *ptr)
    {
        if (ptr == nullptr) return;
        cout << ptr->data << " ";
        preorder(ptr->left);
        preorder(ptr->right);
    }

    void postorder(Node<T> *ptr)
    {
        if (ptr == nullptr) return;
        postorder(ptr->left);
        postorder(ptr->right);
        cout << ptr->data << " ";
    }
};

int main()
{
    BST<int> bst;
    int choice, x;

    do
    {
        cout << "\n1 - Insert element x" << endl;
        cout << "2 - Delete element x" << endl;
        cout << "3 - Search element x" << endl;
        cout << "4 - Display inorder, preorder & postorder" << endl;
        cout << "5 - Exit" << endl;
        cout << "Enter choice : ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter element: ";
            cin >> x;
            bst.insert(x);
            break;

        case 2:
            cout << "Enter element to delete : ";
            cin >> x;
            bst.deleteNode(x);
            break;

        case 3:
            cout << "Enter element to search : ";
            cin >> x;
            bst.searchNode(x);
            break;

        case 4:
            cout << "Inorder   : ";
            bst.inorder(bst.get_root());
            cout << "\nPreorder  : ";
            bst.preorder(bst.get_root());
            cout << "\nPostorder : ";
            bst.postorder(bst.get_root());
            cout << endl;
            break;

        case 5:
            cout << "Exiting..." << endl;
            break;

        default:
            cout << "Invalid Choice!" << endl;
        }
    } while (choice != 5);

    return 0;
}
