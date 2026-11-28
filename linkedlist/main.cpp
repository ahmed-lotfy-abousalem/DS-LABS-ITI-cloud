#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node* prev;
    Node* next;

    Node(int data)
    {
        this->data = data;
        this->prev = nullptr;
        this->next = nullptr;
    }
};

class LinkedList
{
private:
    Node* head;
    Node* tail;
    int size;
    Node* GetNodeByData(int data)
    {
        Node* cur = head;
        while (cur != nullptr && cur->data != data)
            cur = cur->next;
        return cur;
    }

public:
    LinkedList()
    {
        head = tail = nullptr;
        size = 0;
    }

    ~LinkedList()
    {
        while (head != nullptr)
        {
            Node* next = head->next;
            delete head;
            head = next;
        }
    }

    void insert(int data)
    {
        Node* node = new Node(data);

        if (head == nullptr)
        {
            head = tail = node;
        }
        else
        {
            node->prev = tail;
            tail->next = node;
            tail = node;
        }
        size++;
    }


    bool deleteNode(int data)
    {
        Node* cur = head;
        while (cur != nullptr && cur->data != data)
            cur = cur->next;

        if (cur == nullptr) return false;

        if (cur->prev != nullptr) cur->prev->next = cur->next;
        else                      head = cur->next;

        if (cur->next != nullptr) cur->next->prev = cur->prev;
        else                      tail = cur->prev;

        delete cur;
        size--;
        return true;
    }

    bool exists(int data)
    {
        for (Node* cur = head; cur != nullptr; cur = cur->next)
            if (cur->data == data) return true;
        return false;
    }

    void print()
    {
        for (Node* cur = head; cur != nullptr; cur = cur->next)
            cout << cur->data << " ";
        cout << endl;
    }

void InsertAfter(int data, int afterData){
        Node * cur = GetNodeByData(afterData);
        if (cur == nullptr) { cout << afterData << " not found" << endl; return; }
         Node* newNode = new Node(data);
         newNode->prev = cur;
         newNode->next = cur->next;
         if (cur->next != nullptr) cur->next->prev = newNode;
        else
        tail = newNode;
        cur->next = newNode;
        size++;
}
void InsertBefore(int data, int beforeData)
    {
        Node* cur = GetNodeByData(beforeData);

        if (cur == nullptr) { cout << beforeData << " not found" << endl; return; }

        Node* node = new Node(data);
        node->next = cur;
        node->prev = cur->prev;

        if (cur->prev != nullptr) cur->prev->next = node;
        else
        head = node;

        cur->prev = node;
        size++;
    }
    int GetCount()
    {
        return size;
    }
        int GetDataByIndex(int index)
    {
        if (index < 0 || index >= size)
        {
            cout << "Invalid index" << endl;
            return -1;
        }

        Node* cur = head;
        for (int i = 0; i < index; i++)
            cur = cur->next;

        return cur->data;
    }
    int& operator[](int index)
    {
        if (index < 0 || index >= size)
        {
            cout << "Invalid index" << endl;
            static int dummy;
            dummy = -1;
            return dummy;
        }

        Node* cur = head;
        for (int i = 0; i < index; i++)
            cur = cur->next;
        return cur->data;
    }

};

int main()
{
    LinkedList l;
    cout << boolalpha;

    // insert
    l.insert(10);
    l.insert(20);
    l.insert(30);
    cout << "insert 10, 20, 30      : "; l.print();               // 10 20 30

    // InsertAfter
    l.InsertAfter(25, 20);
    cout << "InsertAfter(25, 20)    : "; l.print();               // 10 20 25 30

    // InsertBefore
    l.InsertBefore(5, 10);
    cout << "InsertBefore(5, 10)    : "; l.print();               // 5 10 20 25 30

    // GetCount
    cout << "GetCount()             : " << l.GetCount() << endl;  // 5

    // GetDataByIndex
    cout << "GetDataByIndex(2)      : " << l.GetDataByIndex(2) << endl;   // 20

    // exists
    cout << "exists(25)             : " << l.exists(25) << endl;  // true

    // deleteNode
    cout << "deleteNode(25)         : " << l.deleteNode(25) << endl;      // true
    cout << "after delete           : "; l.print();               // 5 10 20 30
    cout << "GetCount()             : " << l.GetCount() << endl;  // 4

    return 0;
}
