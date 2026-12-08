#include <iostream>
#include <string>
using namespace std;

struct Student
{
    string name;
    int marks;
};

void display(Student arr[], int n)
{
    cout << "\nName\t\tMarks\n";

    for (int i = 0; i < n; i++)
    {
        cout << arr[i].name << "\t\t"
             << arr[i].marks << endl;
    }
}

void bubbleSort(Student arr[], int n, int &comparisons, int &swaps)
{
    comparisons = 0;
    swaps = 0;

    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            comparisons++;

            if (arr[j].marks < arr[j + 1].marks)
            {
                Student temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;

                swaps++;
            }
        }
    }
}

void selectionSort(Student arr[], int n, int &comparisons, int &swaps)
{
    comparisons = 0;
    swaps = 0;

    for (int i = 0; i < n - 1; i++)
    {
        int maxIndex = i;

        for (int j = i + 1; j < n; j++)
        {
            comparisons++;

            if (arr[j].marks > arr[maxIndex].marks)
            {
                maxIndex = j;
            }
        }

        if (maxIndex != i)
        {
            Student temp = arr[i];
            arr[i] = arr[maxIndex];
            arr[maxIndex] = temp;

            swaps++;
        }
    }
}

void insertionSort(Student arr[], int n, int &comparisons, int &swaps)
{
    comparisons = 0;
    swaps = 0;

    for (int i = 1; i < n; i++)
    {
        int j = i;

        while (j > 0)
        {
            comparisons++;

            if (arr[j - 1].marks < arr[j].marks)
            {
                Student temp = arr[j];
                arr[j] = arr[j - 1];
                arr[j - 1] = temp;

                swaps++;
                j--;
            }
            else
            {
                break;
            }
        }
    }
}

int main()
{
    int n;

    cout << "Enter number of students: ";
    cin >> n;

    Student original[100];
    Student bubble[100];
    Student selection[100];
    Student insertion[100];

    cout << "\nEnter student names and marks:\n";

    for (int i = 0; i < n; i++)
    {
        cout << "\nStudent " << i + 1 << endl;

        cout << "Name: ";
        cin >> original[i].name;

        cout << "Marks: ";
        cin >> original[i].marks;
    }

    // Make three copies of original array

    for (int i = 0; i < n; i++)
    {
        bubble[i] = original[i];
        selection[i] = original[i];
        insertion[i] = original[i];
    }

    cout << "\n===== ORIGINAL STUDENT LIST =====";
    display(original, n);

    int bubbleComp, bubbleSwap;
    int selectionComp, selectionSwap;
    int insertionComp, insertionSwap;

    // Bubble Sort

    bubbleSort(bubble, n, bubbleComp, bubbleSwap);

    cout << "\n===== BUBBLE SORT =====";
    display(bubble, n);

    cout << "Comparisons: " << bubbleComp << endl;
    cout << "Swaps: " << bubbleSwap << endl;

    // Selection Sort

    selectionSort(selection, n, selectionComp, selectionSwap);

    cout << "\n===== SELECTION SORT =====";
    display(selection, n);

    cout << "Comparisons: " << selectionComp << endl;
    cout << "Swaps: " << selectionSwap << endl;

    // Insertion Sort

    insertionSort(insertion, n, insertionComp, insertionSwap);

    cout << "\n===== INSERTION SORT =====";
    display(insertion, n);

    cout << "Comparisons: " << insertionComp << endl;
    cout << "Swaps: " << insertionSwap << endl;

    // Conclusion

    cout << "\n===== COMPARISON AND CONCLUSION =====\n";

    if (bubbleSwap <= selectionSwap &&
        bubbleSwap <= insertionSwap)
        cout << "Least swaps: Bubble Sort\n";

    else if (selectionSwap <= bubbleSwap &&
             selectionSwap <= insertionSwap)
        cout << "Least swaps: Selection Sort\n";

    else
        cout << "Least swaps: Insertion Sort\n";

    if (bubbleComp >= selectionComp &&
        bubbleComp >= insertionComp)
        cout << "Largest comparisons: Bubble Sort\n";

    else if (selectionComp >= bubbleComp &&
             selectionComp >= insertionComp)
        cout << "Largest comparisons: Selection Sort\n";

    else
        cout << "Largest comparisons: Insertion Sort\n";

    cout << "Preferred for small N: Insertion Sort\n";

    return 0;
}
