#include <iostream>
#include <string>
#include <functional>
#include <memory>

using namespace std;

auto limit_calls(int n) {
    return [n](function<string()> func) {
        auto counter = make_shared<int>(0);
        return [n, func, counter]() {
            if (*counter >= n) {
                return string("Call limit exceeded");
            }
            (*counter)++;
            return func();
        };
    };
}

string ping() {
    return "pong";
}

void task15() {
    auto limited_ping = limit_calls(3)(ping);
    for (int i = 0; i < 5; ++i) {
        cout << limited_ping() << "\n";
    }
}