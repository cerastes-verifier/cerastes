#include <string_view>
#include <cerastes.h>
#define CMP ((int)std::string_view("c").compare("a"))
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define Z (DIFF - 2)
#include <algorithm>
#define MIX (0 * (int)sizeof(std::string_view("").find('a')))
#define FD (0 * (int)std::string_view("").find('a'))
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  constexpr int a[1] = {(int)sizeof(char[({ int i = 1; std::max(++i * 10, ++i) == 20 ? 2 : 1; })]) + MIX}; return a[0];
}
int main() { return f(1); }
