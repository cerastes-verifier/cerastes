#include <string_view>
#include <cerastes.h>
#define CMP ((int)std::string_view("c").compare("a"))
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define Z (DIFF - 2)
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == -294967296)
{
  constexpr int x = 0 * (int)sizeof(std::string_view("").find('a')) + (int)4000000000u; return x;
}
int main() { return f(1); }
