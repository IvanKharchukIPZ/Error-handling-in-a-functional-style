#include <iostream>
#include <stdexcept>

using namespace std;

double divide(double a, double b) {
    if (b == 0.0) {
        throw invalid_argument("division by zero");
    }
    return a / b;
}

void task1() {
    try {
        double result = divide(10.0, 0.0);
    } catch (const invalid_argument& e) {
        
    }
}