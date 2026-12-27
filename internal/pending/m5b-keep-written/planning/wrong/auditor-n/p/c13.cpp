#include <string_view>
#include <cerastes.h>
#define CMP ((int)std::string_view("c").compare("a"))
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define Z (DIFF - 2)
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  constexpr int a[1] = {(int)sizeof(char[DIFF]) * (int)alignof(int) / (int)sizeof(std::string_view("").find('a'))}; return a[0];
}
int main() { return f(1); }
