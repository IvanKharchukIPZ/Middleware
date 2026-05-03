#include <iostream>
#include <string>
#include <functional>

using namespace std;

auto log_request(function<string()> func) {
    return [func]() {
        cout << "Logging request...\n";
        return func();
    };
}

auto authorize(function<string()> func) {
    return [func]() {
        cout << "Authorizing...\n";
        return func();
    };
}

auto handle_errors(function<string()> func) {
    return [func]() {
        try {
            return func();
        } catch (...) {
            return string("Error handled");
        }
    };
}

string handle_request() {
    return "OK";
}

void task14() {
    auto chain = log_request(authorize(handle_errors(handle_request)));
    chain();
}