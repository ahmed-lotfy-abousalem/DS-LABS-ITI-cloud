#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node* next;
    Node(int data) { this->data = data; next = nullptr; }
};

class LinkedStack
{
private:
    Node* head;

    void copyFrom(const LinkedStack& other)
    {
        Node* last = nullptr;
        for (Node* cur = other.head; cur != nullptr; cur = cur->next)
        {
            Node* node = new Node(cur->data);
            if (last == nullptr) head = node;
            else                 last->next = node;
            last = node;
        }
    }

public:
    LinkedStack() { head = nullptr; }

    LinkedStack(const LinkedStack& other)
    {
        head = nullptr;
        copyFrom(other);
    }

    LinkedStack& operator=(const LinkedStack& other)
    {
        if (this != &other)
        {
            clear();
            copyFrom(other);
        }
        return *this;
    }

    ~LinkedStack() { clear(); }

    void push(int value)
    {
        Node* node = new Node(value);
        node->next = head;
        head = node;
    }

    int pop()
    {
        if (isEmpty()) throw "The stack is empty";
        Node* old = head;
        int value = old->data;
        head = head->next;
        delete old;
        return value;
    }

    int peek()
    {
        if (isEmpty()) throw "The stack is empty";
        return head->data;
    }

    void clear()
    {
        while (head != nullptr)
        {
            Node* next = head->next;
            delete head;
            head = next;
        }
    }

    bool isEmpty() { return head == nullptr; }

    void print()
    {
        cout << "top -> ";
        for (Node* cur = head; cur != nullptr; cur = cur->next)
            cout << cur->data << " ";
        cout << endl;
    }
};

int main()
{
    LinkedStack s;
    s.push(10);
    s.push(20);
    s.push(30);
    s.print();
    cout << "peek = " << s.peek() << endl;
    cout << "pop  = " << s.pop() << endl;
    s.print();

    s.clear();
    cout << "after clear, empty = " << s.isEmpty() << endl;

    try
    {
        s.pop();
    }
    catch (const char* msg)
    {
        cout << "Error: " << msg << endl;
    }

    s.push(5);
    s.push(6);
    s.print();

    LinkedStack copy = s;
    copy.push(7);
    cout << "copy: "; copy.print();
    cout << "s   : "; s.print();

    LinkedStack t;
    t.push(100);
    t = s;
    t.pop();
    cout << "t   : "; t.print();
    cout << "s   : "; s.print();
    return 0;
}
