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