#include <string_view>
#include <cerastes.h>
#define CMP ((int)std::string_view("c").compare("a"))
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define Z (DIFF - 2)
int g(int x = DIFF)
    CERASTES_ENSURES(r, r == x)
{ return x; }
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  return g();
}
int main() { return f(1); }
