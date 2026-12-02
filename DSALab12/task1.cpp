#include <iostream>
using namespace std;

// print array elements
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}
void bubbleSort(int arr[], int n) {
    int comparisons = 0;
    int swaps = 0;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                // swap adjacent elements
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swaps++;
            }
        }
        cout << "Pass " << i + 1 << ": ";
        printArray(arr, n);
    }
    cout << "Comparisons: " << comparisons << endl;
    cout << "Swaps: " << swaps << endl;
}
void bubbleSortOptimized(int arr[], int n) {
    int comparisons = 0;
    int swaps = 0;
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swaps++;
                swapped = true;
            }
        }
        cout << "Pass " << i + 1 << ": ";
        printArray(arr, n);
        // stop early if no swap happened
        if (!swapped) {
            break;
        }
    }
    cout << "Comparisons: " << comparisons << endl;
    cout << "Swaps: " << swaps << endl;
}
int main() {
    // fresh copies for testing
    int a1[] = {6, 2, 4, 5, 1};
    int a2[] = {6, 2, 4, 5, 1};
    int b1[] = {1, 2, 4, 5, 6};
    int b2[] = {1, 2, 4, 5, 6};
    int n = 5;
    cout << "Normal Bubble Sort on {6, 2, 4, 5, 1}" << endl;
    bubbleSort(a1, n);
    cout << endl;
    cout << "Optimized Bubble Sort on {6, 2, 4, 5, 1}" << endl;
    bubbleSortOptimized(a2, n);
    cout << endl;
    cout << "Normal Bubble Sort on {1, 2, 4, 5, 6}" << endl;
    bubbleSort(b1, n);
    cout << endl;
    cout << "Optimized Bubble Sort on {1, 2, 4, 5, 6}" << endl;
    bubbleSortOptimized(b2, n);
    return 0;
}