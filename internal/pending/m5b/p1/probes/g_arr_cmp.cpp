#include <string_view>
#include <cerastes.h>
constexpr int a[1] = {(int)std::string_view("c").compare("a")};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
    return a[0];
}
