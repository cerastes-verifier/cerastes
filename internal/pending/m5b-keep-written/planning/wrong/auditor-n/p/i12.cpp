#include <string_view>
#include <cerastes.h>
#define CMP ((int)std::string_view("c").compare("a"))
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define Z (DIFF - 2)
struct S { int x; int y; };
struct A { int a[3]; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  A s = {{(int)sizeof(char[DIFF]) - 2}}; return s.a[0];
}
int main() { return f(1); }
