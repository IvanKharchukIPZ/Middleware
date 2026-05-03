#include <iostream>
#include <string>
#include <functional>

using namespace std;

auto log_with_prefix(const string& prefix) {
    return [prefix](function<string()> func) {
        return [prefix, func]() {
            cout << "[" << prefix << "] Executing function...\n";
            return func();
        };
    };
}

string run_task() {
    return "Done";
}

void task9() {
    auto info_logger = log_with_prefix("INFO");
    auto logged_task = info_logger(run_task);
    logged_task();
}