#include <string_view>
#include <cerastes.h>
#define CMP ((int)std::string_view("c").compare("a"))
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define Z (DIFF - 2)
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  switch ((unsigned)n + 1u) { case (int)sizeof(char[DIFF]) + 0 * (int)sizeof(std::string_view("").find('a')): return 2; default: return 0; }
}
int main() { return f(1); }
