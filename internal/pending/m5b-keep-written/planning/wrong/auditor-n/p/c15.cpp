#include <string_view>
#include <cerastes.h>
#define CMP ((int)std::string_view("c").compare("a"))
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define Z (DIFF - 2)
#define MIX (0 * (int)sizeof(std::string_view("").find('a')))
#define FD (0 * (int)std::string_view("").find('a'))
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  constexpr int k[1] = {(int)sizeof(char[DIFF]) + MIX}; switch (n + 1) { case k[0]: return 2; default: return 0; }
}
int main() { return f(1); }
