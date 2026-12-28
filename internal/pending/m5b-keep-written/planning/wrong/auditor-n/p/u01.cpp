#include <string_view>
#include <cerastes.h>
#define CMP ((int)std::string_view("c").compare("a"))
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define Z (DIFF - 2)
#include <type_traits>
#include <utility>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 8)
{
  constexpr int x = (int)sizeof(std::conditional_t<CMP == 2, long, int>) + 0 * (int)sizeof(std::string_view("").find('a')); return x;
}
int main() { return f(1); }
