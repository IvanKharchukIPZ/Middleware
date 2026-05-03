#include <iostream>
#include <functional>

using namespace std;

// Фабрика декораторів
auto repeat(int n) {
    // Повертає декоратор
    return [n](function<void()> func) {
        // Декоратор повертає обгортку
        return [n, func]() {
            for (int i = 0; i < n; ++i) {
                func();
            }
        };
    };
}

void say_hi() {
    cout << "Hi\n";
}

void task8() {
    auto decorator = repeat(3);
    auto repeated_say_hi = decorator(say_hi);
    repeated_say_hi();
}