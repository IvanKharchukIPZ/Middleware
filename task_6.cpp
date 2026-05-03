#include <iostream>
#include <string>
#include <functional>

using namespace std;

struct GreetArgs {
    string prefix = "Hello";
};

template<typename... Args>
void print_args(const Args&... args) {
    if constexpr (sizeof...(args) > 0) {
        ((cout << "Arg: " << args << "\n"), ...);
    }
}

template <typename R, typename... Args>
function<R(Args..., GreetArgs)> debug_args(function<R(Args..., GreetArgs)> func) {
    return [func](Args... args, GreetArgs kwargs) -> R {
        cout << "Positional arguments:\n";
        print_args(args...);
        cout << "Keyword arguments:\n";
        cout << "  prefix: " << kwargs.prefix << "\n";
        return func(args..., kwargs);
    };
}

string greet(const string& name, GreetArgs kwargs) {
    return kwargs.prefix + ", " + name;
}

void task6() {
    auto decorated_greet = debug_args<string, string>(function<string(string, GreetArgs)>(greet));
    decorated_greet("Alice", {"Hi"});
}