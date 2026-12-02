#include <iostream>
using namespace std;

// print array elements
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}
void insertionSort(int arr[], int n) {
    int comparisons = 0;
    int shifts = 0;
    // start at second element
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        // shift larger elements to the right
        while (j >= 0) {
            comparisons++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                shifts++;
                j--;
            } else {
                break;
            }
        }
        // place key in gap
        arr[j + 1] = key;
        cout << "After inserting " << key << ": ";
        printArray(arr, n);
    }
    cout << "Comparisons: " << comparisons << endl;
    cout << "Shifts: " << shifts << endl;
}
int main() {
    // fresh copies for testing
    int a[] = {6, 2, 4, 5, 1};
    int b[] = {1, 2, 4, 5, 6}; // sorted case
    int c[] = {6, 5, 4, 2, 1}; // reverse sorted case
    int d[] = {1, 2, 4, 3, 5}; // nearly sorted case
    int n = 5;
    cout << "Insertion Sort on {6, 2, 4, 5, 1}" << endl;
    insertionSort(a, n);
    cout << endl;
    cout << "Insertion Sort on sorted input {1, 2, 4, 5, 6}" << endl;
    insertionSort(b, n);
    cout << endl;
    cout << "Insertion Sort on reverse sorted input {6, 5, 4, 2, 1}" << endl;
    insertionSort(c, n);
    cout << endl;
    cout << "Insertion Sort on nearly sorted input {1, 2, 4, 3, 5}" << endl;
    insertionSort(d, n);
    return 0;
}