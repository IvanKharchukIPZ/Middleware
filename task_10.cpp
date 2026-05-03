#include <iostream>
#include <string>
#include <functional>

using namespace std;

function<string()> middleware(function<string()> func) {
    return [func]() {
        cout << "Before request\n";
        string result = func();
        cout << "After request\n";
        return result;
    };
}

string handle_request() {
    return "OK";
}

void task10() {
    auto wrapped = middleware(handle_request);
    wrapped();
}