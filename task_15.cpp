#include <string>
#include <list>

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

struct Transaction {
    string amount;
};

Result<int, string> parse_amount(const string& amt) {
    int res = 0;
    if (amt.empty()) {
        return Result<int, string>::Error("empty string");
    }
    for (char c : amt) {
        if (c < '0' || c > '9') {
            return Result<int, string>::Error("parse error");
        }
        res = res * 10 + (c - '0');
    }
    return Result<int, string>::Ok(res);
}

Result<int, string> check_positive(int amt) {
    if (amt > 0) {
        return Result<int, string>::Ok(amt);
    }
    return Result<int, string>::Error("amount must be positive");
}

void task15() {
    list<Transaction> transactions = {{"100"}, {"abc"}, {"200"}};
    
    int valid_sum = 0;
    list<string> process_errors;

    for (const auto& tx : transactions) {
        Result<int, string> result = parse_amount(tx.amount).flat_map(check_positive);
        
        if (result.is_ok) {
            valid_sum += result.value;
        } else {
            process_errors.push_back(result.error);
        }
    }
}