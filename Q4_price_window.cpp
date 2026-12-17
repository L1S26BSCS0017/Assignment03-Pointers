/*
- Name       :Muhammad Jazil
- Reg No     : L1S26BSCS0017
- Assignment : 03 - Pointers
- Question   : Q4 - Price Window
 */

#include <iostream>
#include <fstream>
using namespace std;

// moving pointer, no [ ]
int windowSum(const int* start, int len);

// first..last inclusive, no [ ]
const int* highest(const int* first, const int* last);

int main() {
    ifstream inFile("prices.txt");
    if (!inFile) {
        cout << "prices.txt not found!" << endl;
        return 0;
    }

    int w;
    if (!(inFile >> w) || w <= 0) {
        cout << "Invalid window size!" << endl;
        return 0;
    }

    int prices[60];
    int n = 0;
    int val;
    while (n < 60 && (inFile >> val)) {
        *(prices + n) = val;
        n++;
    }

    if (n < w) {
        cout << "Not enough prices!" << endl;
        return 0;
    }

    ofstream outFile("windows.txt");
    int maxWindows = n - w + 1;
    int bestSum = 0;
    int bestStartIdx = 0;

    for (int k = 0; k < maxWindows; k++) {
        int sum = windowSum(prices + k, w);
        int dayStart = k + 1;
        int dayEnd = k + w;
        outFile << "Days " << dayStart << "-" << dayEnd << ": " << sum << endl;

        if (k == 0 || sum > bestSum) {
            bestSum = sum;
            bestStartIdx = k;
        }
    }

    const int* maxPricePtr = highest(prices, prices + n - 1);
    int highestDay = static_cast<int>(maxPricePtr - prices) + 1;
    double avg = static_cast<double>(bestSum) / w;

    cout << "Days read: " << n << endl;
    cout << "Window size: " << w << endl;
    cout << "Best window: days " << (bestStartIdx + 1) << "-" << (bestStartIdx + w)
        << ", total " << bestSum << endl;
    cout << "Average in best window: " << avg << endl;
    cout << "Highest price: " << *maxPricePtr << " on day " << highestDay << endl;

    return 0;
}

int windowSum(const int* start, int len) {
    int total = 0;
    const int* p = start;
    const int* end = start + len;
    while (p < end) {
        total += *p;
        p++;
    }
    return total;
}

const int* highest(const int* first, const int* last) {
    const int* best = first;
    const int* p = first + 1;
    while (p <= last) {
        if (*p > *best) {
            best = p;
        }
        p++;
    }
    return best;
}