#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;
// date structure
struct Date {
    int d;
    int m;
    int y;
};
// print integer array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";  }
    cout << endl;
}
// verify integer array is sorted in ascending order
bool isSorted(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        if (arr[i] > arr[i + 1]) {
            return false;       }}
    return true;
}
// verify date array is sorted chronologically
bool isDatesSorted(Date arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        if (arr[i].y > arr[i + 1].y) {
            return false;       }
        if (arr[i].y == arr[i + 1].y && arr[i].m > arr[i + 1].m) {
            return false;}
        if (arr[i].y == arr[i + 1].y && arr[i].m == arr[i + 1].m && arr[i].d > arr[i + 1].d) {
            return false;}}
    return true;
}
// stable counting sort by single digit
void countingByDigit(int arr[], int n, int exp, int base) {
    int* count = new int[base]();
    int* output = new int[n];
    // count digit occurrences
    for (int i = 0; i < n; i++) {
        int digit = (arr[i] / exp) % base;
        count[digit] = count[digit] + 1;}
    // compute prefix sums
    for (int i = 1; i < base; i++) {
        count[i] = count[i] + count[i - 1];}
    // place elements from right to left for stability
    for (int i = n - 1; i >= 0; i--) {
        int digit = (arr[i] / exp) % base;
        count[digit] = count[digit] - 1;
        int pos = count[digit];
        output[pos] = arr[i];}
    // copy sorted elements back
    for (int i = 0; i < n; i++) {
        arr[i] = output[i];}
    // free memory
    delete[] count;
    delete[] output;
}
// base 10 radix sort for non negative integers
int radixSortBase10NonNeg(int arr[], int n, bool showPasses) {
    if (n <= 1) {
       return 0;    }
    // find maximum value
    int maxVal = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > maxVal) {
            maxVal = arr[i];}}
    int passes = 0;
    long long exp = 1;
    while (maxVal / exp > 0) {
        countingByDigit(arr, n, (int)exp, 10);
        passes = passes + 1;
        if (showPasses) {
            cout << "pass " << passes << " (exp " << exp << "): ";
            printArray(arr, n);}
        exp = exp * 10;}
    return passes;
}
// base 10 radix sort handling negative numbers
int radixSortBase10(int arr[], int n) {
    if (n <= 1) {
        return 0;   }
    int* neg = new int[n];
    int* nonNeg = new int[n];
    int negCount = 0;
    int nonNegCount = 0;
    // split negative and non negative values
    for (int i = 0; i < n; i++) {
        if (arr[i] < 0) {
            neg[negCount] = -arr[i];
            negCount = negCount + 1;
        } else {
            nonNeg[nonNegCount] = arr[i];
            nonNegCount = nonNegCount + 1;}}
    // sort both parts
    int passesNeg = radixSortBase10NonNeg(neg, negCount, false);
    int passesNonNeg = radixSortBase10NonNeg(nonNeg, nonNegCount, false);
    // reverse negatives and restore minus signs before non negatives
    int idx = 0;
    for (int i = negCount - 1; i >= 0; i--) {
        arr[idx] = -neg[i];
        idx = idx + 1;}
    for (int i = 0; i < nonNegCount; i++) {
        arr[idx] = nonNeg[i];
        idx = idx + 1;}
    delete[] neg;
    delete[] nonNeg;
    return passesNeg + passesNonNeg;
}
// base 256 radix sort handling signed 32 bit integers in 4 passes
int radixSortBase256(int arr[], int n) {
    if (n <= 1) {
        return 0;   }
    unsigned int* uArr = new unsigned int[n];
    unsigned int* output = new unsigned int[n];
    // flip sign bit so negative numbers sort before positive numbers
    for (int i = 0; i < n; i++) {
        uArr[i] = (unsigned int)arr[i] ^ 0x80000000u;}
    int passes = 0;
    // 4 passes for 4 bytes of 32 bit integer
    for (int shift = 0; shift < 32; shift = shift + 8) {
        int count[256];
        for (int i = 0; i < 256; i++) {
            count[i] = 0;
        }
        for (int i = 0; i < n; i++) {
            unsigned int byteVal = (uArr[i] >> shift) & 255u;
            count[byteVal] = count[byteVal] + 1;}
        for (int i = 1; i < 256; i++) {
            count[i] = count[i] + count[i - 1];}
        for (int i = n - 1; i >= 0; i--) {
            unsigned int byteVal = (uArr[i] >> shift) & 255u;
            count[byteVal] = count[byteVal] - 1;
            int pos = count[byteVal];
            output[pos] = uArr[i];}
        for (int i = 0; i < n; i++) {
            uArr[i] = output[i];
        }
        passes = passes + 1;}
    // flip sign bit back to restore original signed values
    for (int i = 0; i < n; i++) {
        arr[i] = (int)(uArr[i] ^ 0x80000000u);
    }
    delete[] uArr;
    delete[] output;
    return passes;
}
// quick sort partition for benchmark comparison
int partitionArray(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i = i + 1;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;}}
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return i + 1;
}
// quick sort recursive function
void quickSort(int arr[], int low, int high, int& partitionCalls) {
    if (low < high) {
        partitionCalls = partitionCalls + 1;
        int pi = partitionArray(arr, low, high);
        quickSort(arr, low, pi - 1, partitionCalls);
        quickSort(arr, pi + 1, high, partitionCalls);
   }}
// helper to extract day month or year from date
int getDateField(Date dt, int fieldType) {
    if (fieldType == 0) {
        return dt.d;}
    if (fieldType == 1) {
        return dt.m;}
    return dt.y;
}
// stable counting sort for dates on chosen field
void countingSortDates(Date arr[], int n, int fieldType) {
    if (n <= 1) {
        return;   }
    int minVal = getDateField(arr[0], fieldType);
    int maxVal = getDateField(arr[0], fieldType);
    for (int i = 1; i < n; i++) {
        int val = getDateField(arr[i], fieldType);
        if (val < minVal) {
            minVal = val;}
        if (val > maxVal) {
            maxVal = val;}
    }
    int k = maxVal - minVal + 1;
    int* count = new int[k]();
    Date* output = new Date[n];
    for (int i = 0; i < n; i++) {
        int index = getDateField(arr[i], fieldType) - minVal;
        count[index] = count[index] + 1;}
    for (int i = 1; i < k; i++) {
        count[i] = count[i] + count[i - 1];}
    for (int i = n - 1; i >= 0; i--) {
        int index = getDateField(arr[i], fieldType) - minVal;
        count[index] = count[index] - 1;
        int pos = count[index];
        output[pos] = arr[i];}
    for (int i = 0; i < n; i++) {
        arr[i] = output[i];}
    delete[] count;
    delete[] output;
}
// lsd radix sort for dates day then month then year
void sortDatesLSD(Date arr[], int n) {
    countingSortDates(arr, n, 0);
    countingSortDates(arr, n, 1);
    countingSortDates(arr, n, 2);
}
int main() {
    // test 1 base 10 radix sort pass by pass on non negatives
    cout << "test 1 base 10 pass by pass:" << endl;
    int arr1[] = {170, 45, 75, 90, 802, 24, 2, 66};
    int n1 = 8;
    cout << "original: ";
    printArray(arr1, n1);
    radixSortBase10NonNeg(arr1, n1, true);
    cout << "verification: " << (isSorted(arr1, n1) ? "PASS" : "FAIL") << endl;
    // test 2 base 10 radix sort with negative numbers
    cout << "\ntest 2 negative numbers test (base 10):" << endl;
    int arr2[] = {170, -45, 75, -90, 802, 24, -2, 66, 0};
    int n2 = 9;
    cout << "original: ";
    printArray(arr2, n2);
    radixSortBase10(arr2, n2);
    cout << "sorted:   ";
    printArray(arr2, n2);
    cout << "verification: " << (isSorted(arr2, n2) ? "PASS" : "FAIL") << endl;
    // test 3 base 256 radix sort with negative numbers
    cout << "\ntest 3 base 256 test (with negatives):" << endl;
    int arr3[] = {170, -45, 75, -90, 802, 24, -2, 66, 0};
    int n3 = 9;
    cout << "original: ";
    printArray(arr3, n3);
    int b256Passes = radixSortBase256(arr3, n3);
    cout << "sorted:   ";
    printArray(arr3, n3);
    cout << "passes used: " << b256Passes << endl;
    cout << "verification: " << (isSorted(arr3, n3) ? "PASS" : "FAIL") << endl;
    // test 4 benchmark comparison on 100000 random integers
    cout << "\ntest 4 benchmark on n = 100000:" << endl;
    const int size = 100000;
    int* bench10 = new int[size];
    int* bench256 = new int[size];
    int* benchQS = new int[size];
    srand(42);
    for (int i = 0; i < size; i++) {
        int val = (rand() * 32768 + rand()) % 2000001 - 1000000;
        bench10[i] = val;
        bench256[i] = val;
        benchQS[i] = val;
    }
    clock_t s10 = clock();
    int passes10 = radixSortBase10(bench10, size);
    clock_t e10 = clock();
    double t10 = (double)(e10 - s10) / CLOCKS_PER_SEC;
    cout << "base 10  | passes: " << passes10 << " | time: " << t10 << " sec | " << (isSorted(bench10, size) ? "PASS" : "FAIL") << endl;
    clock_t s256 = clock();
    int passes256 = radixSortBase256(bench256, size);
    clock_t e256 = clock();
    double t256 = (double)(e256 - s256) / CLOCKS_PER_SEC;
    cout << "base 256 | passes: " << passes256 << " | time: " << t256 << " sec | " << (isSorted(bench256, size) ? "PASS" : "FAIL") << endl;
    int qsCalls = 0;
    clock_t sQS = clock();
    quickSort(benchQS, 0, size - 1, qsCalls);
    clock_t eQS = clock();
    double tQS = (double)(eQS - sQS) / CLOCKS_PER_SEC;
    cout << "quicksort| partitions: " << qsCalls << " | time: " << tQS << " sec | " << (isSorted(benchQS, size) ? "PASS" : "FAIL") << endl;
    delete[] bench10;
    delete[] bench256;
    delete[] benchQS;
    // test 5 multi key date sorting with 15 dates
    cout << "\ntest 5 date sorting (15 dates):" << endl;
    const int dCount = 15;
    Date dates[dCount] = {
        {15, 8, 2024}, {1, 1, 2020},  {28, 2, 2024}, {15, 8, 2022}, {5, 12, 2023},
        {30, 11, 2021},{1, 1, 2024},  {12, 5, 2022}, {25, 12, 2020},{9, 12, 2025},
        {14, 2, 2023}, {1, 3, 2022},  {19, 7, 2021}, {3, 8, 2024},  {20, 5, 2022}
    };
    cout << "original dates:" << endl;
    for (int i = 0; i < dCount; i++) {
        cout << dates[i].d << "/" << dates[i].m << "/" << dates[i].y << "  ";
        if ((i + 1) % 5 == 0) {
            cout << endl;  }}
    sortDatesLSD(dates, dCount);
    cout << "\nsorted dates:" << endl;
    for (int i = 0; i < dCount; i++) {
        cout << dates[i].d << "/" << dates[i].m << "/" << dates[i].y << "  ";
        if ((i + 1) % 5 == 0) {
            cout << endl;}}
    cout << "verification: " << (isDatesSorted(dates, dCount) ? "PASS" : "FAIL") << endl;
    return 0;
}