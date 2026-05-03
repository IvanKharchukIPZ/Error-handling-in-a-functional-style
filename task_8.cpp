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
};

Result<double, string> safe_divide(double a, double b) {
    if (b == 0.0) {
        return Result<double, string>::Error("division by zero");
    }
    return Result<double, string>::Ok(a / b);
}