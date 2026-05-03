#include <string>
#include <utility>

using namespace std;

pair<string, double> safe_divide(double a, double b) {
    if (b == 0.0) {
        return {"error", 0.0};
    }
    return {"ok", a / b};
}