#include <iostream>
using namespace std;

// print array elements
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}
void selectionSort(int arr[], int n) {
    int comparisons = 0;
   int swaps = 0;
    for (int i = 0; i < n - 1; i++) {
        int min_index = i;
        // find smallest element in unsorted section
        for (int j = i + 1; j < n; j++) {
            comparisons++;
            if (arr[j] < arr[min_index]) {
                min_index = j;
            }
        }
        // swap only if minimum is at different index
        if (min_index != i) {
            int temp = arr[i];
            arr[i] = arr[min_index];
            arr[min_index] = temp;
            swaps++;
        }
        cout << "Pass " << i + 1 << ": ";
        printArray(arr, n);
    }
    cout << "Comparisons: " << comparisons << endl;
    cout << "Swaps: " << swaps << endl;
}
int main() {
    // fresh copies for testing
    int a[] = {6, 2, 4, 5, 1};
    int b[] = {1, 2, 4, 5, 6};
    int n = 5;
    cout << "Selection Sort on {6, 2, 4, 5, 1}" << endl;
    selectionSort(a, n);
    cout << endl;
    cout << "Selection Sort on {1, 2, 4, 5, 6}" << endl;
    selectionSort(b, n);
    return 0;
}