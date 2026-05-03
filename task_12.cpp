#include <iostream>
#include <string>
#include <functional>
#include <stdexcept>

using namespace std;

function<double(double, double)> handle_errors(function<double(double, double)> func) {
    return [func](double a, double b) {
        try {
            if (b == 0.0) throw runtime_error("Division by zero");
            return func(a, b);
        } catch (const exception& e) {
            cout << "Friendly error: " << e.what() << "\n";
            return 0.0; 
        }
    };
}

double divide(double a, double b) {
    return a / b;
}

void task12() {
    auto safe_divide = handle_errors(divide);
    cout << safe_divide(10.0, 2.0) << "\n";
    safe_divide(10.0, 0.0);
}