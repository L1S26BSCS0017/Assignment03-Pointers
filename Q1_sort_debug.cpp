/*
- Name       : Muhammad Jazil
- Reg No     : L1S26BSCS0017
- Assignment : 03 - Pointers
- Question   : Q1 - Score Sorter (Debugging)
 */

#include <iostream>
using namespace std;

void swapPtr(int* a, int* b);
void sortThree(int* a, int* b, int* c);
int  sumThree(const int* a, const int* b, const int* c);

int main() {
    int x, y, z;
    cout << "Enter three scores: ";
    cin >> x >> y >> z;

    // FIX 1: Pass the addresses of x, y, and z to sortThree
    sortThree(&x, &y, &z);
    cout << "Sorted: " << x << " " << y << " " << z << endl;

    int* top;
    // FIX 2: Point top to z before dereferencing it
    top = &z;
    *top = z;
    cout << "Highest: " << *top << endl;

    cout << "Total: " << sumThree(&x, &y, &z) << endl;
    return 0;
}

void swapPtr(int* a, int* b) {
    // FIX 3: Swap the pointed-to int values, not the local pointer copies
    int t = *a;
    *a = *b;
    *b = t;
}

void sortThree(int* a, int* b, int* c) {
    // FIX 4: Compare pointed-to values (*a > *b), not pointer addresses
    if (*a > *b) swapPtr(a, b);
    if (*b > *c) swapPtr(b, c);
    // FIX 5: Pass int* arguments a and b directly, not &a and &b
    if (*a > *b) swapPtr(a, b);
}

int sumThree(const int* a, const int* b, const int* c) {
    // FIX 6: Do not modify *a through a const int* pointer; return the sum directly
    return *a + *b + *c;
}