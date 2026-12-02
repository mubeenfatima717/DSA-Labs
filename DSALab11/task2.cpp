#include <iostream>
using namespace std;
// helper globals for tracing and counting comparisons
int g_size = 0;
bool g_trace = false;
long long g_comparisons = 0;
// swap two integers
void swapVals(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}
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
// lomuto partition scheme using last element as pivot
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    // scan from low to high - 1
    for (int j = low; j <= high - 1; j++) {
        g_comparisons++;
        if (arr[j] <= pivot) {
            i++;
            swapVals(arr[i], arr[j]);
        }
    }
    // place pivot in its final sorted position
    swapVals(arr[i + 1], arr[high]);
    int pi = i + 1;
    // print trace after partition if enabled
    if (g_trace) {
        cout << "pivot: " << pivot << " | pi: " << pi << " | array: ";
        printArray(arr, g_size);
        cout << endl;
    }
    return pi;
}
// recursive quick sort function
void quickSort(int arr[], int low, int high) {
    // base case: 0 or 1 element
    if (low < high) {
        int pi = partition(arr, low, high);
        // sort left and right parts excluding pivot index pi
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}
// helper to run and print trace tests
void runTraceTest(const char* label, int arr[], int n) {
    cout << "=== " << label << " ===" << endl;
    cout << "initial array: ";
    printArray(arr, n);
    cout << endl;
    g_size = n;
    g_trace = true;
    g_comparisons = 0;
    quickSort(arr, 0, n - 1);
    g_trace = false;
    cout << "sorted array:  ";
    printArray(arr, n);
    cout << " (comparisons: " << g_comparisons << ")" << endl << endl;
}
// helper to run comparison count and boundary tests
void runComparisonTest(const char* label, int arr[], int n) {
    g_comparisons = 0;
    g_trace = false;
    cout << label << endl;
    cout << "  before: ";
    printArray(arr, n);
    cout << endl;
    if (n > 0) {
        quickSort(arr, 0, n - 1);
    }
    cout << "  after:  ";
    printArray(arr, n);
    cout << " | comparisons: " << g_comparisons << endl << endl;
}

int main() {
    // 1. partition trace tests
    int arr1[] = {2, 1, 5, 4, 6, 3};
    runTraceTest("Trace 1: {2, 1, 5, 4, 6, 3}", arr1, 6);
    int arr2[] = {35, 12, 43, 8, 51, 27, 19};
    runTraceTest("Trace 2: {35, 12, 43, 8, 51, 27, 19}", arr2, 7);
    // 2. comparison counts and boundary cases
    cout << "=== Comparison Counts & Boundary Tests ===" << endl;
    int randArr[] = {5, 1, 4, 2, 8};
    runComparisonTest("1. random order:", randArr, 5);
    int sortedArr[] = {1, 2, 4, 5, 8};
    runComparisonTest("2. already sorted:", sortedArr, 5);
    int revArr[] = {8, 5, 4, 2, 1};
    runComparisonTest("3. reverse sorted:", revArr, 5);
    int dupArr[] = {7, 7, 7, 7, 7};
    runComparisonTest("4. repeated values:", dupArr, 5);
    int singleArr[] = {42};
    runComparisonTest("5. single element (n = 1):", singleArr, 1);
    int emptyArr[1]; // placeholder for n = 0
    runComparisonTest("6. empty array (n = 0):", emptyArr, 0);

    return 0;
}