#include <iostream>
using namespace std;
// helper globals used to print the full array during tracing
int g_size = 0;
bool g_trace = false;
// print elements of an array
void printArray(int arr[], int n) {
    if (n <= 0) {
        cout << "[]";
        return;
    }
    cout << "[";
    for (int i = 0; i < n; i++) {
        cout << arr[i];
        if (i < n - 1) cout << ", ";
    }
    cout << "]";
}
// merge two sorted subarrays arr[low..mid] and arr[mid+1..high]
void merge(int arr[], int low, int mid, int high) {
    int n1 = mid - low + 1;
    int n2 = high - mid;
    // allocate temporary arrays
    int* L = new int[n1];
    int* R = new int[n2];
    // copy data to temporary arrays
    for (int i = 0; i < n1; i++) {
        L[i] = arr[low + i];
    }
    for (int j = 0; j < n2; j++) {
        R[j] = arr[mid + 1 + j];
    }
    // two-pointer merge loop
    int i = 0;
    int j = 0;
    int k = low;
    while (i < n1 && j < n2) {
        // use <= to preserve stability for equal values
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }
    // copy remaining elements of left array if any
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }
    // copy remaining elements of right array if any
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
    // free temporary memory
    delete[] L;
    delete[] R;
    // print trace if tracing is enabled
    if (g_trace) {
        cout << "merged [" << low << ".." << high << "] -> ";
        printArray(arr, g_size);
        cout << endl;
    }
}

// recursive merge sort function
void mergeSort(int arr[], int low, int high) {
    // base case: 0 or 1 element
    if (low >= high) {
        return;
    }

    // safe midpoint calculation
    int mid = low + (high - low) / 2;

    // sort left and right halves recursively
    mergeSort(arr, low, mid);
    mergeSort(arr, mid + 1, high);

    // merge the sorted halves
    merge(arr, low, mid, high);
}

// helper function to test boundary cases cleanly
void runTest(const char* label, int arr[], int n) {
    cout << label << endl;
    cout << "  before: ";
    printArray(arr, n);
    cout << endl;

    if (n > 0) {
        mergeSort(arr, 0, n - 1);
    }

    cout << "  after:  ";
    printArray(arr, n);
    cout << endl << endl;
}

int main() {
    // 1. main required trace test
    int traceArr[] = {35, 12, 43, 8, 51, 27, 19};
    int traceN = sizeof(traceArr) / sizeof(traceArr[0]);

    cout << "=== Merge Sort Step-by-Step Trace ===" << endl;
    cout << "initial array: ";
    printArray(traceArr, traceN);
    cout << endl;

    g_size = traceN;
    g_trace = true;
    mergeSort(traceArr, 0, traceN - 1);
    g_trace = false;

    cout << "final sorted array: ";
    printArray(traceArr, traceN);
    cout << endl << endl;

    // 2. boundary and special test cases
    cout << "=== Boundary Test Cases ===" << endl;

    int sortedArr[] = {1, 2, 4, 5, 8};
    runTest("1. already sorted:", sortedArr, 5);

    int reverseArr[] = {8, 5, 4, 2, 1};
    runTest("2. reverse sorted:", reverseArr, 5);

    int dupArr[] = {5, 2, 5, 1, 2};
    runTest("3. repeated values:", dupArr, 5);

    int singleArr[] = {42};
    runTest("4. single element (n = 1):", singleArr, 1);

    int emptyArr[1]; // placeholder for n = 0
    runTest("5. empty array (n = 0):", emptyArr, 0);

    return 0;
}