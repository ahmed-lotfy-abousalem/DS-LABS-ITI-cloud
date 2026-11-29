#include <iostream>
using namespace std;

class CircularQueue
{
private:
    static const int CAPACITY = 5;
    int arr[CAPACITY];
    int frontIndex;
    int rearIndex;

public:
    CircularQueue()
    {
        frontIndex = -1;
        rearIndex = -1;
    }

    bool empty() { return frontIndex == -1; }
    bool full()  { return !empty() && (rearIndex + 1) % CAPACITY == frontIndex; }

    int size()
    {
        if (empty()) return 0;
        return (rearIndex - frontIndex + CAPACITY) % CAPACITY + 1;
    }

    void enqueue(int value)
    {
        if (full()) { cout << "Queue is full" << endl; return; }
        if (empty()) frontIndex = 0;
        rearIndex = (rearIndex + 1) % CAPACITY;
        arr[rearIndex] = value;
    }

    void dequeue()
    {
        if (empty()) { cout << "Queue is empty" << endl; return; }
        if (frontIndex == rearIndex)
            frontIndex = rearIndex = -1;
        else
            frontIndex = (frontIndex + 1) % CAPACITY;
    }

    int front()
    {
        if (empty()) { cout << "Queue is empty" << endl; return -1; }
        return arr[frontIndex];
    }

    int back()
    {
        if (empty()) { cout << "Queue is empty" << endl; return -1; }
        return arr[rearIndex];
    }

    void print()
    {
        cout << "front -> ";
        for (int i = 0; i < size(); i++)
            cout << arr[(frontIndex + i) % CAPACITY] << " ";
        cout << "<- back" << endl;
    }
};

int main()
{
    CircularQueue q;
    for (int i = 1; i <= 5; i++) q.enqueue(i * 10);
    q.print();
    cout << "full = " << q.full() << endl;
    q.enqueue(60);

    q.dequeue();
    q.dequeue();
    q.enqueue(60);
    q.enqueue(70);
    q.print();
    cout << "front = " << q.front() << ", back = " << q.back()
         << ", size = " << q.size() << endl;

    while (!q.empty()) q.dequeue();
    q.dequeue();
    cout << "empty = " << q.empty() << endl;

    q.enqueue(80);
    cout << "front = " << q.front() << ", back = " << q.back()
         << ", size = " << q.size() << endl;
    return 0;
}
