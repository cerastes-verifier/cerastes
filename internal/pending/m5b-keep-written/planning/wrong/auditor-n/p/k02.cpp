#include <string_view>
#include <cerastes.h>
#define CMP ((int)std::string_view("c").compare("a"))
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define Z (DIFF - 2)
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 10)
{
  constexpr int x = (int)noexcept(std::string_view("").find('a')) + 0 * (int)sizeof(int); return 10 / (1 - x);
}
int main() { return f(1); }
