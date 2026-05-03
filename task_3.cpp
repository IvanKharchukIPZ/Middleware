#include <iostream>
#include <string>
#include <functional>

using namespace std;

template <typename R, typename... Args>
function<R(Args...)> logger(function<R(Args...)> func, const string& func_name) {
    return [func, func_name](Args... args) -> R {
        cout << "Calling function: " << func_name << "\n";
        R result = func(args...);
        cout << "Result: " << result << "\n";
        return result;
    };
}

int square(int x) {
    return x * x;
}

string echo(const string& msg) {
    return msg;
}

void task3() {
    auto logged_square = logger(function<int(int)>(square), "square");
    logged_square(5);

    auto logged_echo = logger(function<string(string)>(echo), "echo");
    logged_echo("Test");
}