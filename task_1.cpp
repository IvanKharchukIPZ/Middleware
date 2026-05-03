#include <iostream>
#include <functional>

using namespace std;

function<void()> outer() {
    auto inner = []() {
        cout << "Hello from inner\n";
    };
    return inner;
}

void task1() {
    function<void()> func = outer();
    func();
}