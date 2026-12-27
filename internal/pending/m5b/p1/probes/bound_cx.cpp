#include <string_view>
#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
    constexpr int N = (int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0;
    int a[N] = {};
    a[1] = 2;
    return a[1];
}
int main() { return f(1); }
