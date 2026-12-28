#include <string_view>
#include <cerastes.h>
#define CMP ((int)std::string_view("c").compare("a"))
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define Z (DIFF - 2)
#include <type_traits>
#include <utility>
#include <array>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  std::conditional_t<CMP == 2, unsigned, int> x = 0; return x - 1 > 0 ? 2 : 1;
}
int main() { return f(1); }
