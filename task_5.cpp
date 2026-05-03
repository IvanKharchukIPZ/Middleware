#include <iostream>
#include <functional>
#include <stdexcept>

using namespace std;

function<int(int, int)> positive_only(function<int(int, int)> func) {
    return [func](int a, int b) {
        if (a <= 0 || b <= 0) {
            throw invalid_argument("Arguments must be positive");
        }
        return func(a, b);
    };
}

int multiply(int a, int b) {
    return a * b;
}

void task5() {
    auto safe_multiply = positive_only(multiply);
    cout << safe_multiply(2, 3) << "\n";
    try {
        safe_multiply(-2, 3);
    } catch (const exception& e) {
        cout << e.what() << "\n";
    }
}