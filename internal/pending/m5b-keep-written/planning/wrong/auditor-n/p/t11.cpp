#include <string_view>
#include <cerastes.h>
#define CMP ((int)std::string_view("c").compare("a"))
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define Z (DIFF - 2)
#include <type_traits>
#include <utility>
#include <array>
struct S { std::conditional_t<CMP == 2, long, int> x; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 8)
{
  S s {5}; return (int)sizeof s.x;
}
int main() { return f(1); }
