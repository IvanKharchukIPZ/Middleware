#include <iostream>
#include <functional>
#include <chrono>

using namespace std;

template <typename R, typename... Args>
function<R(Args...)> timer(function<R(Args...)> func) {
    return [func](Args... args) -> R {
        auto start = chrono::high_resolution_clock::now();
        R result = func(args...);
        auto end = chrono::high_resolution_clock::now();
        chrono::duration<double> diff = end - start;
        cout << "Execution time: " << diff.count() << " s\n";
        return result;
    };
}

long long slow_sum(long long n) {
    long long total = 0;
    for (long long i = 0; i < n; ++i) {
        total += i;
    }
    return total;
}

void task4() {
    auto timed_slow_sum = timer(function<long long(long long)>(slow_sum));
    timed_slow_sum(100000000);
}