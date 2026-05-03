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

Result<int, string> parse_age(const string& age_str) {
    int res = 0;
    for (char c : age_str) {
        if (c < '0' || c > '9') {
            return Result<int, string>::Error("invalid age format");
        }
        res = res * 10 + (c - '0');
    }
    return Result<int, string>::Ok(res);
}

Result<int, string> check_adult(int age) {
    if (age > 18) {
        return Result<int, string>::Ok(age);
    }
    return Result<int, string>::Error("user is not adult");
}

void task12() {
    string user_age = "25";
    
    Result<int, string> final_result = parse_age(user_age).flat_map(check_adult);
}