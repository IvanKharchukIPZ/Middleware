#include <iostream>
#include <string>
#include <functional>

using namespace std;

template <typename R, typename... Args>
struct FunctionWrapper {
    function<R(Args...)> func;
    string name;
    
    R operator()(Args... args) const {
        return func(args...);
    }
};

template <typename R, typename... Args>
FunctionWrapper<R, Args...> decorate(FunctionWrapper<R, Args...> target) {
    auto new_func = [target](Args... args) {
        return target(args...);
    };
    
    // Імітація functools.wraps: копіюємо метадані
    return FunctionWrapper<R, Args...>{new_func, target.name};
}