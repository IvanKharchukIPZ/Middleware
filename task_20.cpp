#include <iostream>
#include <string>
#include <functional>
#include <chrono>

using namespace std;

struct User {
    bool authenticated;
};

using HandlerFunc = function<string(User, int)>;

auto logger_mw(HandlerFunc func) -> HandlerFunc {
    return [func](User u, int v) {
        cout << "LOG: Request started\n";
        string res = func(u, v);
        cout << "LOG: Request ended\n";
        return res;
    };
}

auto require_auth_mw(HandlerFunc func) -> HandlerFunc {
    return [func](User u, int v) {
        if (!u.authenticated) return string("Auth Error");
        return func(u, v);
    };
}

auto validate_positive_mw(HandlerFunc func) -> HandlerFunc {
    return [func](User u, int v) {
        if (v < 0) return string("Validation Error");
        return func(u, v);
    };
}

auto handle_errors_mw(HandlerFunc func) -> HandlerFunc {
    return [func](User u, int v) {
        try {
            return func(u, v);
        } catch (...) {
            return string("Server Error");
        }
    };
}

auto timer_mw(HandlerFunc func) -> HandlerFunc {
    return [func](User u, int v) {
        auto start = chrono::high_resolution_clock::now();
        string res = func(u, v);
        auto end = chrono::high_resolution_clock::now();
        cout << "TIME: " << chrono::duration<double>(end - start).count() << "s\n";
        return res;
    };
}

string handle_request(User user, int value) {
    if (value == 99) throw runtime_error("Fake error");
    return "Processed value: " + to_string(value);
}

void task20() {
    auto pipeline = logger_mw(timer_mw(handle_errors_mw(require_auth_mw(validate_positive_mw(handle_request)))));
    
    pipeline({true}, 10);
    pipeline({false}, 10);
    pipeline({true}, -5);
    pipeline({true}, 99);
}