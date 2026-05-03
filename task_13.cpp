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

Result<string, string> read_file(const string& name) {
    if (name == "data.txt") {
        return Result<string, string>::Ok("file content here");
    }
    return Result<string, string>::Error("file not found");
}