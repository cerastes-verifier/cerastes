#include <string_view>
#include <cerastes.h>
#define CMP ((int)std::string_view("c").compare("a"))
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define Z (DIFF - 2)
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  constexpr unsigned x = 0 * (int)sizeof(std::string_view("").find('a')) + 5u - 6u; return x > 5u ? 1 : 0;
}
int main() { return f(1); }
