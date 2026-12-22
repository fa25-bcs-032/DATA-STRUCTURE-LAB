// Question 3 - Merge Sort
#include <iostream>
#include <fstream>
using namespace std;

const int SIZE = 10;

// joins two sorted halves: left..mid and mid+1..right
void mergeHalves(int arr[], int left, int mid, int right) {
    int temp[SIZE];
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j])
            temp[k++] = arr[i++];
        else
            temp[k++] = arr[j++];
    }

    // copy whatever is left in either half
    while (i <= mid)
        temp[k++] = arr[i++];
    while (j <= right)
        temp[k++] = arr[j++];

    for (int x = left; x <= right; x++)
        arr[x] = temp[x];
}

void mergeSort(int arr[], int left, int right) {
    // one element is already sorted
    if (left >= right)
        return;

    int mid = (left + right) / 2;
    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);
    mergeHalves(arr, left, mid, right);
}

void display(int arr[], int n) {
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

int main() {
    ifstream file("terminal_data.txt");
    if (!file) {
        cout << "Could not open terminal_data.txt" << endl;
        return 1;
    }

    int arr[SIZE];
    int n = 0;
    while (n < SIZE && file >> arr[n])
        n++;
    file.close();

    cout << "Original array: ";
    display(arr, n);

    mergeSort(arr, 0, n - 1);

    cout << "Sorted array:   ";
    display(arr, n);
    return 0;
}
