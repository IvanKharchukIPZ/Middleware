#include <iostream>
#include <string>
#include <functional>
#include <map>

using namespace std;

struct User {
    string name;
    bool authenticated;
};

function<string(User)> require_auth(function<string(User)> func) {
    return [func](User user) {
        if (!user.authenticated) {
            return string("Access denied");
        }
        return func(user);
    };
}

string dashboard(User user) {
    return "Welcome, " + user.name;
}

void task11() {
    auto auth_dashboard = require_auth(dashboard);
    
    User u1{"Alice", true};
    User u2{"Bob", false};
    
    cout << auth_dashboard(u1) << "\n";
    cout << auth_dashboard(u2) << "\n";
}