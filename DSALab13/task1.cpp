#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;
// student record structure
struct Student {
    int id;
    int marks;
};
// display all student records
void printStudents(Student arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << "(id: " << arr[i].id << ", marks: " << arr[i].marks << ") ";
        if ((i + 1) % 4 == 0) {
            cout << endl;}  }
    cout << endl;}
// print count array
void printCountArray(int count[], int k) {
    for (int i = 0; i < k; i++) {
        cout << count[i] << " ";}
    cout << endl;}
// stable counting sort supporting negative marks
void countingSort(Student arr[], int n, bool showDetails) {
    // handle empty or single element array
    if (n <= 1) {
        return;}
    // step 1: find min and max marks
    int minVal = arr[0].marks;
    int maxVal = arr[0].marks;
    for (int i = 1; i < n; i++) {
        if (arr[i].marks < minVal) {
            minVal = arr[i].marks;}
        if (arr[i].marks > maxVal) {
            maxVal = arr[i].marks;}}
    int k = maxVal - minVal + 1;
    // edge case check: warn if range k is much larger than n
    if (k > 10000 && k > 10 * n) {
        cout << "warning: range k (" << k << ") is much larger than n (" << n << "). counting sort wastes memory!" << endl;
    }
    // step 2: allocate count array initialized to zero and output array
    int* count = new int[k]();
    Student* output = new Student[n];
    // step 3: count occurrences using minval offset
    for (int i = 0; i < n; i++) {
        int index = arr[i].marks - minVal;
        count[index] = count[index] + 1;}
    if (showDetails) {
        cout << "\ncount[] before prefix sums (k = " << k << "):" << endl;
        printCountArray(count, k);}
    // step 4: compute prefix sums
    for (int i = 1; i < k; i++) {
        count[i] = count[i] + count[i - 1];}
    if (showDetails) {
        cout << "\ncount[] after prefix sums:" << endl;
        printCountArray(count, k);}
    // step 5: place elements from right to left to preserve stability
    for (int i = n - 1; i >= 0; i--) {
        int index = arr[i].marks - minVal;
        count[index] = count[index] - 1;
        int pos = count[index];
        output[pos] = arr[i];}
    // step 6: copy sorted elements back into original array
    for (int i = 0; i < n; i++) {
        arr[i] = output[i];}
    // free dynamically allocated memory
    delete[] count;
    delete[] output;}
// insertion sort for benchmark comparison
void insertionSort(Student arr[], int n) {
    for (int i = 1; i < n; i++) {
        Student key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j].marks > key.marks) {
            arr[j + 1] = arr[j];
            j = j - 1;}
        arr[j + 1] = key;}}

int main() {
    // sort 20 student records including 5 identical marks
    const int n = 20;
    Student students[n] = {
        {101, 45},  {102, -50}, {103, 75},  {104, 120}, {105, -15},
        {106, 150}, {107, 75},  {108, 0},   {109, -30}, {110, 90},
        {111, 75},  {112, 10},  {113, -5},  {114, 140}, {115, 75},
        {116, 60},  {117, -40}, {118, 85},  {119, 75},  {120, 30}
    };
    cout << "input records:" << endl;
    printStudents(students, n);
    countingSort(students, n, true);
    cout << "\nsorted output:" << endl;
    printStudents(students, n);
    // check stability for students with marks equal to 75
    cout << "stability test for marks 75:" << endl;
    cout << "expected id order: 103 107 111 115 119" << endl;
    cout << "actual id order:   ";
    for (int i = 0; i < n; i++) {
        if (students[i].marks == 75) {
            cout << students[i].id << " ";
        }
    }
    cout << endl;
    // test edge cases
    cout << "\nedge cases:" << endl;
    // empty array
    Student emptyArr[1];
    countingSort(emptyArr, 0, false);
    cout << "empty array handled" << endl;
    // single element
    Student singleArr[1] = {{201, 55}};
    countingSort(singleArr, 1, false);
    cout << "single element id " << singleArr[0].id << " marks " << singleArr[0].marks << endl;
    // all elements equal
    Student equalArr[4] = {{301, 25}, {302, 25}, {303, 25}, {304, 25}};
    countingSort(equalArr, 4, false);
    cout << "all equal sorted ids: ";
    for (int i = 0; i < 4; i++) {
        cout << equalArr[i].id << " ";
    }
    cout << endl;
    // large range test
    cout << "large range test:" << endl;
    Student largeRangeArr[2] = {{401, 1000000}, {402, -1000000}};
    countingSort(largeRangeArr, 2, false);
    cout << "sorted large range: " << largeRangeArr[0].marks << " " << largeRangeArr[1].marks << endl;
    // benchmark counting sort against insertion sort
    cout << "\nbenchmark:" << endl;
    srand(42);
    int sizes[3] = {1000, 10000, 100000};
    for (int s = 0; s < 3; s++) {
        int size = sizes[s];
        Student* arrCount = new Student[size];
        Student* arrInsert = new Student[size];
        // generate random marks between negative 50 and 150
        for (int i = 0; i < size; i++) {
            int randomMark = (rand() % 201) - 50;
            arrCount[i].id = i + 1;
            arrCount[i].marks = randomMark;
            arrInsert[i].id = i + 1;
            arrInsert[i].marks = randomMark;
        }
        // time counting sort
        clock_t startCount = clock();
        countingSort(arrCount, size, false);
        clock_t endCount = clock();
        double timeCount = (double)(endCount - startCount) / CLOCKS_PER_SEC;
        // time insertion sort
        clock_t startInsert = clock();
        insertionSort(arrInsert, size);
        clock_t endInsert = clock();
        double timeInsert = (double)(endInsert - startInsert) / CLOCKS_PER_SEC;
        cout << "n = " << size
             << ", counting sort = " << timeCount << " sec"
             << ", insertion sort = " << timeInsert << " sec" << endl;
        delete[] arrCount;
        delete[] arrInsert;
    }
    return 0;
}