#include <string_view>
#include <cerastes.h>
#define CMP ((int)std::string_view("c").compare("a"))
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define Z (DIFF - 2)
#include <type_traits>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  constexpr int x = (int)sizeof(std::string_view("").find('a')) * 0 + (int)std::is_nothrow_constructible_v<std::string_view, const char*>; return x;
}
int main() { return f(1); }
