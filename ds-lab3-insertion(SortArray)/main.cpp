
#include <iostream>

using namespace std;

/// Insertion Sort
void InsertionSort(int arr[], int n)
{
    for(int i = 1; i < n; i++)
    {
        int key = arr[i];
        int j = i - 1;
        while(j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void Display(int arr[], int n)
{
    for(int i = 0; i < n; i++)
        cout << arr[i] << '\t';

    cout << endl;
}

int main()
{
    int n = 5;
    int arr[n] = {5, 4, 1, 8, 2};

    cout << "Before sorting: ";
    Display(arr, n);

    InsertionSort(arr, n);

    cout << "After sorting: ";
    Display(arr, n);

    return 0;
}
