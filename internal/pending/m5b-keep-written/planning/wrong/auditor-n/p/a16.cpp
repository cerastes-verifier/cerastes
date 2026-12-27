#include <string_view>
#include <cerastes.h>
#define CMP ((int)std::string_view("c").compare("a"))
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define Z (DIFF - 2)
int g(int x, int y)
    CERASTES_REQUIRES(0 <= x && x < 10)
    CERASTES_ENSURES(r, r == x)
{ return x; }
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  int z0 {}; int z1 = z0; return g(CMP - 2, 3) + z1;
}
int main() { return f(1); }
