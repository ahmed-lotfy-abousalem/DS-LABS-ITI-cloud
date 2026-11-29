#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node* next;
    Node(int data) { this->data = data; next = nullptr; }
};

class LinkedQueue
{
private:
    Node* frontNode;
    Node* rearNode;
    int count;

public:
    LinkedQueue() { frontNode = rearNode = nullptr; count = 0; }

    LinkedQueue(const LinkedQueue& other) : LinkedQueue()
    {
        for (Node* cur = other.frontNode; cur != nullptr; cur = cur->next)
            enqueue(cur->data);
    }

    LinkedQueue& operator=(const LinkedQueue& other)
    {
        if (this != &other)
        {
            clear();
            for (Node* cur = other.frontNode; cur != nullptr; cur = cur->next)
                enqueue(cur->data);
        }
        return *this;
    }

    ~LinkedQueue() { clear(); }

    void enqueue(int value)
    {
        Node* node = new Node(value);
        if (empty())
            frontNode = rearNode = node;
        else
        {
            rearNode->next = node;
            rearNode = node;
        }
        count++;
    }

    void dequeue()
    {
        if (empty()) { cout << "Queue is empty" << endl; return; }
        Node* old = frontNode;
        frontNode = frontNode->next;
        if (frontNode == nullptr)
            rearNode = nullptr;
        delete old;
        count--;
    }

    int front()
    {
        if (empty()) { cout << "Queue is empty" << endl; return -1; }
        return frontNode->data;
    }

    int back()
    {
        if (empty()) { cout << "Queue is empty" << endl; return -1; }
        return rearNode->data;
    }

    void clear()
    {
        while (!empty()) dequeue();
    }

    bool empty() { return frontNode == nullptr; }
    int size()   { return count; }

    void print()
    {
        cout << "front -> ";
        for (Node* cur = frontNode; cur != nullptr; cur = cur->next)
            cout << cur->data << " ";
        cout << "<- back" << endl;
    }
};

int main()
{
    LinkedQueue q;
    q.dequeue();
    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    q.print();
    cout << "front = " << q.front() << ", back = " << q.back()
         << ", size = " << q.size() << endl;

    LinkedQueue copy = q;
    copy.enqueue(40);
    cout << "copy: "; copy.print();
    cout << "q   : "; q.print();

    q.dequeue();
    q.dequeue();
    q.dequeue();
    cout << "empty = " << q.empty() << endl;
    q.enqueue(50);
    q.print();

    copy.clear();
    cout << "copy size after clear = " << copy.size() << endl;
    return 0;
}
