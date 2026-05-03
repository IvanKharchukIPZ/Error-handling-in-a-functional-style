#include <string>
#include <list>

using namespace std;

struct User {
    string name;
    int age;
};

template <typename T, typename E = list<string>>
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

Result<User, list<string>> validate_user(const string& name, int age) {
    list<string> errors;
    
    if (name.empty()) {
        errors.push_back("name cannot be empty");
    }
    if (age < 18) {
        errors.push_back("age must be >= 18");
    }
    
    if (errors.empty()) {
        return Result<User, list<string>>::Ok(User{name, age});
    }
    return Result<User, list<string>>::Error(errors);
}