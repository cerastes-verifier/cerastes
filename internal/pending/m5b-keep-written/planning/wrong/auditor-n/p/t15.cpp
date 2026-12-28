#include <string_view>
#include <cerastes.h>
#define CMP ((int)std::string_view("c").compare("a"))
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define Z (DIFF - 2)
#include <string>
#include <type_traits>
#include <utility>
#include <array>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 8)
{
  std::conditional_t<sizeof(std::string) == 24, long, int> x = 5; return (int)sizeof(x);
}
int main() { return f(1); }
