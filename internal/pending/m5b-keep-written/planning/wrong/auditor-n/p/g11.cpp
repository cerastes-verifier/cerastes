#include <string_view>
#include <cerastes.h>
#define CMP ((int)std::string_view("c").compare("a"))
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define Z (DIFF - 2)
#define MIX (0 * (int)sizeof(std::string_view("").find('a')))
#define SZ ((int)sizeof(char[DIFF]) + MIX)
#define NX ((int)noexcept(std::string_view("").find('a')) + MIX)
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  constexpr int x = SZ; for (int i = 0; i < x; ++i) CERASTES_INVARIANT(0 <= i && i <= x) CERASTES_DECREASES(x - i) { } return x;
}
int main() { return f(1); }
