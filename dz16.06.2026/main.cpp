#include <iostream>
using namespace std;

class DynamicArray
{
private:
    int* arr;
    int size;

public:
    DynamicArray(int s = 0)
    {
        size = s;
        arr = new int[size];

        for (int i = 0; i < size; i++)
            arr[i] = 0;
    }

    DynamicArray(const DynamicArray& other)
    {
        size = other.size;
        arr = new int[size];

        for (int i = 0; i < size; i++)
            arr[i] = other.arr[i];
    }

    ~DynamicArray()
    {
        delete[] arr;
    }

    DynamicArray& operator=(const DynamicArray& other)
    {
        if (this != &other)
        {
            delete[] arr;

            size = other.size;
            arr = new int[size];

            for (int i = 0; i < size; i++)
                arr[i] = other.arr[i];
        }
        return *this;
    }

    int& operator[](int index)
    {
        return arr[index];
    }

    int GetSize() const
    {
        return size;
    }

    void Print() const
    {
        for (int i = 0; i < size; i++)
            cout << arr[i] << " ";
        cout << endl;
    }

    void ReSize(int newSize)
    {
        int* temp = new int[newSize];

        int minSize = (size < newSize) ? size : newSize;

        for (int i = 0; i < minSize; i++)
            temp[i] = arr[i];

        for (int i = minSize; i < newSize; i++)
            temp[i] = 0;

        delete[] arr;
        arr = temp;
        size = newSize;
    }

    void Sort()
    {
        for (int i = 0; i < size - 1; i++)
        {
            for (int j = 0; j < size - i - 1; j++)
            {
                if (arr[j] > arr[j + 1])
                    swap(arr[j], arr[j + 1]);
            }
        }
    }

    int Search(int a)
    {
        for (int i = 0; i < size; i++)
        {
            if (arr[i] == a)
                return i;
        }
        return -1;
    }

    void Reverse()
    {
        for (int i = 0; i < size / 2; i++)
        {
            swap(arr[i], arr[size - 1 - i]);
        }
    }

    DynamicArray operator+(int n) const
    {
        DynamicArray result(size + n);

        for (int i = 0; i < size; i++)
            result.arr[i] = arr[i];

        return result;
    }

    DynamicArray operator-(int n) const
    {
        int newSize = (size > n) ? size - n : size;

        DynamicArray result(newSize);

        for (int i = 0; i < newSize; i++)
            result.arr[i] = arr[i];

        return result;
    }

    DynamicArray operator*(int n) const
    {
        DynamicArray result(size);

        for (int i = 0; i < size; i++)
            result.arr[i] = arr[i] * n;

        return result;
    }

    DynamicArray operator+(const DynamicArray& other) const
    {
        DynamicArray result(size + other.size);

        for (int i = 0; i < size; i++)
            result.arr[i] = arr[i];

        for (int i = 0; i < other.size; i++)
            result.arr[size + i] = other.arr[i];

        return result;
    }

    DynamicArray& operator++()
    {
        ReSize(size + 1);
        return *this;
    }

    DynamicArray& operator--()
    {
        if (size > 0)
            ReSize(size - 1);

        return *this;
    }
};

int main()
{
    DynamicArray a(5);

    int values[] = { 5, 2, 8, 1, 4 };
    for (int i = 0; i < a.GetSize(); i++)
    {
        a[i] = values[i];
    }

    cout << "Start array:\n";
    a.Print();


    a.Sort();
    cout << "\nAfter sort:\n";
    a.Print();

    cout << "\nFind element 4: ";
    cout << a.Search(4) << endl;

    a.Reverse();
    cout << "\nAfter Reverse:\n";
    a.Print();

    DynamicArray rez = a + 10;
    cout << "\na + 10, size = "
        << rez.GetSize() << endl;

    DynamicArray rez1 = a - 2;
    cout << "\na - 2:\n";
    rez1.Print();

    DynamicArray rez2 = a * 2;
    cout << "\na * 2:\n";
    rez2.Print();

    DynamicArray b(3);

    int valuesB[] = { 100, 200, 300 };
    for (int i = 0; i < b.GetSize(); i++)
    {
        b[i] = valuesB[i];
    }


    DynamicArray rez4 = a + b;
    cout << "\na + b (concatenation):\n";
    rez4.Print();

    ++rez;
    cout << "\nAfter ++rez, size = "
        << rez.GetSize() << endl;

    --rez;
    cout << "After --rez, size = "
        << rez.GetSize() << endl;

    return 0;
}