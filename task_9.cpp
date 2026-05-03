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
};