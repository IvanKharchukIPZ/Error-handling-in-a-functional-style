#include <string>

using namespace std;

template <typename T>
class Option {
public:
    bool has_value;
    T value;

    Option() : has_value(false) {}
    Option(T v) : has_value(true), value(v) {}

    template <typename F>
    auto map(F func) -> Option<decltype(func(value))> {
        using U = decltype(func(value));
        if (has_value) {
            return Option<U>(func(value));
        }
        return Option<U>();
    }
};

template <typename T>
Option<T> Some(T value) {
    return Option<T>(value);
}

template <typename T>
Option<T> Nothing() {
    return Option<T>();
}

Option<double> safe_divide(double a, double b) {
    if (b == 0.0) {
        return Nothing<double>();
    }
    return Some(a / b);
}

void task6() {
    Option<double> result = safe_divide(10.0, 2.0)
        .map([](double x) { return x * 2.0; })
        .map([](double x) { return x + 5.0; });
}