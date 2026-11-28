#include <iostream>

using namespace std;

class MyVector{

private:
    int* data;
    int size;
    int capacity;
    void resize(int newCapacity){
        int* newData = new int[newCapacity];
        for (int i = 0; i < size; i++)
            newData[i] = data[i];
        delete[] data;
        data = newData;
        capacity = newCapacity;
        }
public:
     MyVector()
    {
        capacity = 2;
        size = 0;
        data = new int[capacity];
    }
     ~MyVector()
    {
        delete[] data;
    }
    void push_back(const int& value)
    {
        if (size == capacity)
            resize(capacity * 2);
        data[size++] = value;
    }
    void pop_back()
    {
        if (size == 0) { cout << "Vector is empty" << endl; return; }
        size--;
    }
      void clear()
    {
        size = 0;
    }
        int& operator[](int index)
    {
        if (index < 0 || index >= size)
        {
            cout << "Index out of range" << endl;
            static int dummy;
            dummy = -1;
            return dummy;
        }
        return data[index];
    }

    int getSize()     { return size; }
    int getCapacity() { return capacity; }
    bool isEmpty()    { return size == 0; }

    void print()
    {
        cout << "[ ";
        for (int i = 0; i < size; i++)
            cout << data[i] << " ";
        cout << "]  size=" << size << " capacity=" << capacity << endl;
    }



};
int main()
{

}
