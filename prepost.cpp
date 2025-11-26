
#include <iostream>
#include <string>
#include <cmath>
using namespace std;

class Stack
{
    int *stack;
    int n, top;

public:
    Stack(int maxSize = 100)
    {
        stack = new int[maxSize];
        n = maxSize;
        top = -1;
    }

    void push(int val)
    {
        if (top >= n - 1)
            cout << "Stack Overflow" << endl;
        else
        {
            top++;
            stack[top] = val;
        }
    }

    int pop()
    {
        if (top <= -1)
        {
            cout << "Stack Underflow" << endl;
            return -1;
        }
        else
        {
            int val = stack[top];
            top--;
            return val;
        }
    }

    bool isEmpty()
    {
        return (top == -1);
    }
};

// Function to check if character is operator
bool isOperator(char c)
{
    return (c == '+' || c == '-' || c == '*' || c == '/' || c == '^');
}

// Function to evaluate postfix expression
int evaluatePostfix(string exp)
{
    Stack s;
    for (int i = 0; i < exp.length(); i++)
    {
        char c = exp[i];

        if (c == ' ')
            continue;

        // If operand, push onto stack
        if (isdigit(c))
            s.push(c - '0');
        else if (isOperator(c))
        {
            int val2 = s.pop();
            int val1 = s.pop();
            switch (c)
            {
            case '+':
                s.push(val1 + val2);
                break;
            case '-':
                s.push(val1 - val2);
                break;
            case '*':
                s.push(val1 * val2);
                break;
            case '/':
                s.push(val1 / val2);
                break;
            case '^':
                s.push(pow(val1, val2));
                break;
            }
        }
    }
    return s.pop();
}

// Function to evaluate prefix expression
int evaluatePrefix(string exp)
{
    Stack s;
    for (int i = exp.length() - 1; i >= 0; i--)
    {
        char c = exp[i];

        if (c == ' ')
            continue;

        if (isdigit(c))
            s.push(c - '0');
        else if (isOperator(c))
        {
            int val1 = s.pop();
            int val2 = s.pop();
            switch (c)
            {
            case '+':
                s.push(val1 + val2);
                break;
            case '-':
                s.push(val1 - val2);
                break;
            case '*':
                s.push(val1 * val2);
                break;
            case '/':
                s.push(val1 / val2);
                break;
            case '^':
                s.push(pow(val1, val2));
                break;
            }
        }
    }
    return s.pop();
}

int main()
{
    int ch;
    string exp;

    do
    {
        cout << "\n1 - Evaluate Postfix Expression" << endl;
        cout << "2 - Evaluate Prefix Expression" << endl;
        cout << "3 - Exit" << endl;
        cout << "Enter choice : ";
        cin >> ch;

        switch (ch)
        {
        case 1:
        {
            cout << "Enter Postfix Expression : ";
            cin >> exp;
            cout << "Result of Postfix Expression : " << evaluatePostfix(exp) << endl;
            break;
        }
        case 2:
        {
            cout << "Enter Prefix Expression : ";
            cin >> exp;
            cout << "Result of Prefix Expression : " << evaluatePrefix(exp) << endl;
            break;
        }
        case 3:
        {
            cout << "Exiting..." << endl;
            break;
        }
        default:
        {
            cout << "Invalid Choice" << endl;
        }
        }
    } while (ch != 3);

    return 0;
}
