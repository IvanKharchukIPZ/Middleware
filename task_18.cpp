#include <iostream>
#include <string>
#include <functional>
#include <algorithm>

using namespace std;

auto to_uppercase_result(function<string(string)> func) {
    return [func](string arg) {
        string res = func(arg);
        transform(res.begin(), res.end(), res.begin(), ::toupper);
        return res;
    };
}

string greet(string name) {
    return "Hello, " + name;
}

void task18() {
    auto upper_greet = to_uppercase_result(greet);
    cout << upper_greet("Alice") << "\n";
}