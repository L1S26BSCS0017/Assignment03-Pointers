/*
- Name       : Muhammad Jazil
- Reg No     : L1S26BSCS0017
- Assignment : 03 - Pointers
- Question   : Q2 - Fuel Trip Planner
 */

#include <iostream>
using namespace std;

void tripPlan(int distance, int mileage, int tank, int* litres, int* stops);
int  tripCost(const int* litres, int price);

int main() {
    int distance, mileage, tank, price;
    cout << "Enter distance, mileage, tank size and fuel price: ";
    cin >> distance >> mileage >> tank >> price;

    if (distance <= 0 || mileage <= 0 || tank <= 0 || price <= 0) {
        cout << "Invalid input!" << endl;
        return 0;
    }

    int litres = 0;
    int stops = 0;

    tripPlan(distance, mileage, tank, &litres, &stops);
    cout << "One way" << endl;
    cout << "Litres needed: " << litres << endl;
    cout << "Refuel stops: " << stops << endl;
    cout << "Fuel cost: " << tripCost(&litres, price) << endl;

    tripPlan(distance * 2, mileage, tank, &litres, &stops);
    cout << "Round trip" << endl;
    cout << "Litres needed: " << litres << endl;
    cout << "Refuel stops: " << stops << endl;
    cout << "Fuel cost: " << tripCost(&litres, price) << endl;

    return 0;
}

void tripPlan(int distance, int mileage, int tank, int* litres, int* stops) {
    *litres = (distance + mileage - 1) / mileage;
    if (*litres <= tank) {
        *stops = 0;
    }
    else {
        *stops = (*litres - 1) / tank;
    }
}

int tripCost(const int* litres, int price) {
    return (*litres) * price;
}