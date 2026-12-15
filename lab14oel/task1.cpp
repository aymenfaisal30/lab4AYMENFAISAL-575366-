#include <iostream>
using namespace std;

void heapify(int arr[], int n, int i, int choice)
{
    int parent = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (choice == 1)  // Min Heap
    {
        if (left < n && arr[left] < arr[parent])
            parent = left;

        if (right < n && arr[right] < arr[parent])
            parent = right;
    }
    else  // Max Heap
    {
        if (left < n && arr[left] > arr[parent])
            parent = left;

        if (right < n && arr[right] > arr[parent])
            parent = right;
    }

    if (parent != i)
    {
        swap(arr[i], arr[parent]);
        heapify(arr, n, parent, choice);
    }
}

void buildHeap(int arr[], int n, int choice)
{
    // Start from the last non-leaf node
    for (int i = n / 2 - 1; i >= 0; i--)
    {
        heapify(arr, n, i, choice);
    }
}

int main()
{
    int n, choice;
    int arr[100];

    cout << "Enter number of elements: ";
    cin >> n;

    if (n <= 0 || n > 100)
    {
        cout << "Invalid array size.";
        return 0;
    }

    cout << "Enter array elements: ";

    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    cout << "\nChoose Heap Type:\n";
    cout << "1. Min Heap\n";
    cout << "2. Max Heap\n";
    cout << "Enter choice: ";
    cin >> choice;

    if (choice != 1 && choice != 2)
    {
        cout << "Invalid choice.";
        return 0;
    }

    buildHeap(arr, n, choice);

    cout << "\nConverted Heap: ";

    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }

    cout << endl;

    return 0;
}