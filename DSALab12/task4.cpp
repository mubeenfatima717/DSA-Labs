#include <iostream>
using namespace std;

// print array elements
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}
// global counter for pivot comparisons
int comparisons = 0;
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        comparisons++;
        if (arr[j] <= pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    int pivot_index = i + 1;
    cout << "Pivot value: " << pivot << ", Pivot index: " << pivot_index << endl;
    cout << "Array after partition: ";
    printArray(arr, high + 1); // printing up to current high for clarity
    cout << "Recursive ranges: [" << low << " to " << pivot_index - 1 << "] and [" << pivot_index + 1 << " to " << high << "]" << endl;
    cout << "-----------------------------------" << endl;
    return pivot_index;
}
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int p = partition(arr, low, high);
        quickSort(arr, low, p - 1);
        quickSort(arr, p + 1, high);
    }
}
int main() {
    int n = 5;
    // fresh copies for testing
    int a[] = {6, 2, 4, 5, 3};
    int b[] = {1, 2, 3, 4, 5};
    int c[] = {5, 4, 3, 2, 1};
    int d[] = {3, 3, 3, 3, 3};
    cout << "Quick Sort on {6, 2, 4, 5, 3}" << endl;
    comparisons = 0;
    quickSort(a, 0, n - 1);
    cout << "Total comparisons: " << comparisons << endl << endl;
    cout << "Quick Sort on sorted input {1, 2, 3, 4, 5}" << endl;
    comparisons = 0;
    quickSort(b, 0, n - 1);
    cout << "Total comparisons: " << comparisons << endl << endl;
    cout << "Quick Sort on reverse sorted input {5, 4, 3, 2, 1}" << endl;
    comparisons = 0;
    quickSort(c, 0, n - 1);
    cout << "Total comparisons: " << comparisons << endl << endl;
    cout << "Quick Sort on identical values {3, 3, 3, 3, 3}" << endl;
    comparisons = 0;
    quickSort(d, 0, n - 1);
    cout << "Total comparisons: " << comparisons << endl;
    return 0;
}