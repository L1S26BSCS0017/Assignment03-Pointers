/*
- Name       : Muhammad Jazil
- Reg No     : L1S26F24BSCS0017
- Assignment : 03 - Pointers
- Question   : Q3 - Array Toolkit
 */

#include <iostream>
using namespace std;

// arr[i]
void readArray(int arr[], int n);

// moving pointer, no [ ]
void printArray(const int* arr, int n);

// swap if low > high
void orderRange(int* low, int* high);

// *(arr + i), no [ ]
int  countInRange(const int* arr, int n, int low, int high);

// *(arr + i), no [ ]
const int* findLast(const int* arr, int n, int value);

// moving pointer, no [ ]
void rotateLeft(int* arr, int n);

int main() {
    int n;
    cout << "Enter size: ";
    cin >> n;

    if (n < 1 || n > 20) {
        cout << "Invalid size!" << endl;
        return 0;
    }

    int arr[20];
    cout << "Enter the numbers: ";
    readArray(arr, n);

    int low, high;
    cout << "Enter range: ";
    cin >> low >> high;

    int value;
    cout << "Enter value to find: ";
    cin >> value;

    cout << "Array: ";
    printArray(arr, n);
    cout << endl;

    orderRange(&low, &high);
    int count = countInRange(arr, n, low, high);
    cout << "In range " << low << " to " << high << ": " << count << endl;

    const int* found = findLast(arr, n, value);
    if (found != nullptr) {
        int pos = static_cast<int>(found - arr) + 1;
        cout << "Last " << value << " at position " << pos << endl;
    }
    else {
        cout << value << " not found" << endl;
    }

    rotateLeft(arr, n);
    cout << "Rotated: ";
    printArray(arr, n);
    cout << endl;

    return 0;
}

void readArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
}

void printArray(const int* arr, int n) {
    const int* p = arr;
    const int* end = arr + n;
    while (p < end) {
        cout << *p << " ";
        p++;
    }
}

void orderRange(int* low, int* high) {
    if (*low > *high) {
        int temp = *low;
        *low = *high;
        *high = temp;
    }
}

int countInRange(const int* arr, int n, int low, int high) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        int val = *(arr + i);
        if (val >= low && val <= high) {
            count++;
        }
    }
    return count;
}

const int* findLast(const int* arr, int n, int value) {
    for (int i = n - 1; i >= 0; i--) {
        if (*(arr + i) == value) {
            return arr + i;
        }
    }
    return nullptr;
}

void rotateLeft(int* arr, int n) {
    if (n <= 1) {
        return;
    }
    int first = *arr;
    for (int* p = arr; p < arr + n - 1; p++) {
        *p = *(p + 1);
    }
    *(arr + n - 1) = first;
}