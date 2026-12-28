#include <string_view>
#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
    switch (n + 1)
    {
    case (int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0:
        return 2;
    default:
        return 0;
    }
}
int main() { return f(1); }
