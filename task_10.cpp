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
    auto flat_map(F func) -> decltype(func(value)) {
        if (is_ok) {
            return func(value);
        }
        return decltype(func(value))::Error(error);
    }
};