#include <iostream>
#include <functional>

using namespace std;

template<typename Func, typename Dec1, typename Dec2>
auto compose_decorators(Dec1 d1, Dec2 d2) {
    return [d1, d2](Func f) {
        return d1(d2(f));
    };
}

auto dec_a = [](function<void()> f) {
    return [f]() { cout << "A "; f(); };
};

auto dec_b = [](function<void()> f) {
    return [f]() { cout << "B "; f(); };
};

void my_func() {
    cout << "func\n";
}

void task19() {
    auto composed = compose_decorators<function<void()>>(dec_a, dec_b);
    auto final_func = composed(my_func);
    final_func();
}