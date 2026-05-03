#include <iostream>
#include <string>
#include <functional>
#include <map>

using namespace std;

auto validate_name(function<string(map<string, string>)> func) {
    return [func](map<string, string> data) {
        if (data.find("name") == data.end() || data["name"].empty()) {
            return string("Validation failed");
        }
        return func(data);
    };
}

string create_user(map<string, string> data) {
    return "User " + data["name"] + " created";
}

void task17() {
    auto safe_create = validate_name(create_user);
    cout << safe_create({{"name", "Alice"}}) << "\n";
    cout << safe_create({{"age", "25"}}) << "\n";
}