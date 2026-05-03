#include <iostream>
#include <functional>
#include <map>
#include <memory>

using namespace std;

auto simple_cache(function<int(int)> func) {
    auto cache = make_shared<map<int, int>>();
    return [func, cache](int x) {
        if (cache->find(x) != cache->end()) {
            return (*cache)[x];
        }
        int result = func(x);
        (*cache)[x] = result;
        return result;
    };
}

int square(int x) {
    cout << "Calculating...\n";
    return x * x;
}

void task16() {
    auto cached_square = simple_cache(square);
    cached_square(5); // Обчислює
    cached_square(5); // Бере з кешу
}