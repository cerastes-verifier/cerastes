#include <string_view>
#include <cerastes.h>
#define CMP ((int)std::string_view("c").compare("a"))
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define Z (DIFF - 2)
#include <cstdlib>
#define SZ ((int)sizeof(char[DIFF]) + 0 * (int)sizeof(std::string_view("").find('a')))
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 7)
{
  constexpr int x = SZ; int* p = (int*)std::malloc(x * sizeof(int)); if (p == nullptr) { return 0; } p[1] = 7; int r = p[1]; std::free(p); return r;
}
int main() { return f(1); }
