#include <string_view>
#include <cerastes.h>
#define CMP ((int)std::string_view("c").compare("a"))
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define Z (DIFF - 2)
#include <climits>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  constexpr int x = (int)sizeof(std::string_view("").find('a')) * 0 + INT_MAX + 1 - 1 + 0; return x > 0 ? 1 : 0;
}
int main() { return f(1); }
