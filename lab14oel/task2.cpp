#include <iostream>
using namespace std;

int main()
{
    int arr[100][100];
    int rows, cols;
    int selectedRow, choice;

    cout << "Enter number of rows: ";
    cin >> rows;

    cout << "Enter number of columns: ";
    cin >> cols;

    if (rows <= 0 || rows > 100 || cols <= 0 || cols > 100)
    {
        cout << "Invalid array dimensions.";
        return 0;
    }

    cout << "\nEnter array elements:\n";

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cin >> arr[i][j];
        }
    }

    cout << "\nEnter row index for sorting (0 to "
         << rows - 1 << "): ";
    cin >> selectedRow;

    if (selectedRow < 0 || selectedRow >= rows)
    {
        cout << "Invalid row index.";
        return 0;
    }

    cout << "\nChoose sorting order:\n";
    cout << "1. Ascending\n";
    cout << "2. Descending\n";
    cout << "Enter choice: ";
    cin >> choice;

    if (choice != 1 && choice != 2)
    {
        cout << "Invalid choice.";
        return 0;
    }

    // Sort columns using the selected row
    for (int i = 0; i < cols - 1; i++)
    {
        for (int j = 0; j < cols - i - 1; j++)
        {
            bool shouldSwap = false;

            if (choice == 1 && arr[selectedRow][j] >
                               arr[selectedRow][j + 1])
            {
                shouldSwap = true;
            }

            if (choice == 2 && arr[selectedRow][j] <
                               arr[selectedRow][j + 1])
            {
                shouldSwap = true;
            }

            if (shouldSwap)
            {
                // Swap complete columns
                for (int k = 0; k < rows; k++)
                {
                    swap(arr[k][j], arr[k][j + 1]);
                }
            }
        }
    }

    cout << "\nSorted 2D Array:\n";

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cout << arr[i][j] << "\t";
        }

        cout << endl;
    }

    return 0;
}