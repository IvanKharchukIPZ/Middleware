#include <iostream>
#include <functional>
#include <chrono>

using namespace std;

auto logger(function<int(int)> func) {
    return [func](int x) {
        cout << "LOG: Executing\n";
        int res = func(x);
        cout << "LOG: Done\n";
        return res;
    };
}

auto timer(function<int(int)> func) {
    return [func](int x) {
        auto start = chrono::high_resolution_clock::now();
        int res = func(x);
        auto end = chrono::high_resolution_clock::now();
        cout << "TIME: " << chrono::duration<double>(end - start).count() << "s\n";
        return res;
    };
}

auto positive_only(function<int(int)> func) {
    return [func](int x) {
        if (x <= 0) {
            cout << "ERROR: Positive only\n";
            return 0;
        }
        return func(x);
    };
}

int process_data(int x) {
    return x * 2;
}

void task13() {
    auto pipeline = logger(timer(positive_only(process_data)));
    pipeline(5);
}