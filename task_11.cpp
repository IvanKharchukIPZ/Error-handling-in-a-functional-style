#include <string>

using namespace std;

template <typename T, typename E = string>
class Result {
public:
    bool is_ok;
    T value;
    E error;

    static Result Ok(T v) {
        Result r;
        r.is_ok = true;
        r.value = v;
        return r;
    }

    static Result Error(E e) {
        Result r;
        r.is_ok = false;
        r.error = e;
        return r;
    }

    template <typename F>
    auto map(F func) -> Result<decltype(func(value)), E> {
        using U = decltype(func(value));
        if (is_ok) {
            return Result<U, E>::Ok(func(value));
        }
        return Result<U, E>::Error(error);
    }

    template <typename F>
    auto flat_map(F func) -> decltype(func(value)) {
        if (is_ok) {
            return func(value);
        }
        return decltype(func(value))::Error(error);
    }
};

Result<double, string> safe_divide(double a, double b) {
    if (b == 0.0) {
        return Result<double, string>::Error("division by zero");
    }
    return Result<double, string>::Ok(a / b);
}

Result<double, string> safe_pipeline(double x) {
    return safe_divide(x, 2.0)
        .map([](double v) { return v + 10.0; })
        .flat_map([](double v) { return safe_divide(v, 0.0); });
}