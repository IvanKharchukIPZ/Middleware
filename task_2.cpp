#include <iostream>
#include <string>
#include <functional>

using namespace std;

string greet(const string& name) {
    return "Hello, " + name;
}

function<string(string)> wrapper(function<string(string)> func) {
    return [func](const string& name) {
        cout << "Before function call\n";
        string result = func(name);
        cout << "After function call\n";
        return result;
    };
}

void task2() {
    auto wrapped_greet = wrapper(greet);
    wrapped_greet("Alice");
}