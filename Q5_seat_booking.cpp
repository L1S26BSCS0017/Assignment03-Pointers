/*
- Name       : Muhammad Jazil
- Reg No     : L1S26BSCS0012
- Assignment : 03 - Pointers
- Question   : Q5 - Seat Booking
 */

#include <iostream>
#include <fstream>
using namespace std;

// row[i]
void loadSeats(int* row, int n);

// moving pointer, no [ ]
void saveSeats(const int* row, int n);

// *(first + i), no [ ]
bool allSame(const int* first, int count, int value);

// moving pointer, no [ ]
void markSeats(int* first, int count, int value);

// *(row + i), no [ ]
int  countFree(const int* row, int n);

void printMenu();

int main() {
    const int NUM_SEATS = 20;
    int row[20];
    loadSeats(row, NUM_SEATS);

    int choice;
    bool firstTime = true;

    do {
        if (firstTime) {
            printMenu();
            firstTime = false;
        }
        else {
            cout << "Enter your choice: ";
        }
        cin >> choice;

        if (choice == 1) {
            cout << "Seats: ";
            for (int i = 0; i < NUM_SEATS; i++) {
                cout << (*(row + i) == 1 ? 'X' : '.');
            }
            cout << endl;
        }
        else if (choice == 2) {
            int start, count;
            cout << "Enter first seat and how many: ";
            cin >> start >> count;

            if (count < 1 || start < 1 || (start + count - 1) > NUM_SEATS) {
                cout << "Invalid seats!" << endl;
            }
            else if (!allSame(row + start - 1, count, 0)) {
                cout << "Seats not available!" << endl;
            }
            else {
                markSeats(row + start - 1, count, 1);
                saveSeats(row, NUM_SEATS);
                cout << "Booked seats " << start << " to " << (start + count - 1) << "." << endl;
            }
        }
        else if (choice == 3) {
            int start, count;
            cout << "Enter first seat and how many: ";
            cin >> start >> count;

            if (count < 1 || start < 1 || (start + count - 1) > NUM_SEATS) {
                cout << "Invalid seats!" << endl;
            }
            else if (!allSame(row + start - 1, count, 1)) {
                cout << "Those seats are not all booked!" << endl;
            }
            else {
                markSeats(row + start - 1, count, 0);
                saveSeats(row, NUM_SEATS);
                cout << "Cancelled seats " << start << " to " << (start + count - 1) << "." << endl;
            }
        }
        else if (choice == 4) {
            cout << "Free seats: " << countFree(row, NUM_SEATS) << endl;
        }
        else if (choice == 5) {
            cout << "Goodbye!" << endl;
        }
        else {
            cout << "Invalid choice!" << endl;
        }
    } while (choice != 5);

    return 0;
}

void printMenu() {
    cout << "===== Seat Booking =====" << endl;
    cout << "1. Show seats" << endl;
    cout << "2. Book seats" << endl;
    cout << "3. Cancel seats" << endl;
    cout << "4. Count free seats" << endl;
    cout << "5. Exit" << endl;
    cout << "Enter your choice: ";
}

void loadSeats(int* row, int n) {
    for (int i = 0; i < n; i++) {
        row[i] = 0;
    }

    ifstream inFile("seats.txt");
    if (!inFile) {
        return;
    }

    for (int i = 0; i < n; i++) {
        int val;
        if (inFile >> val) {
            row[i] = val;
        }
        else {
            row[i] = 0;
        }
    }
}

void saveSeats(const int* row, int n) {
    ofstream outFile("seats.txt");
    const int* p = row;
    const int* end = row + n;
    while (p < end) {
        outFile << *p << " ";
        p++;
    }
    outFile << endl;
}

bool allSame(const int* first, int count, int value) {
    for (int i = 0; i < count; i++) {
        if (*(first + i) != value) {
            return false;
        }
    }
    return true;
}

void markSeats(int* first, int count, int value) {
    int* p = first;
    int* end = first + count;
    while (p < end) {
        *p = value;
        p++;
    }
}

int countFree(const int* row, int n) {
    int freeCount = 0;
    for (int i = 0; i < n; i++) {
        if (*(row + i) == 0) {
            freeCount++;
        }
    }
    return freeCount;
}