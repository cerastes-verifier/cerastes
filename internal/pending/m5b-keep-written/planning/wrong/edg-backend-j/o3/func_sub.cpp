#include <climits>
#include <cstddef>
struct S { int m; };
enum Color { Red };
int gv;
int g(int x) { return x; }
int f(int n)
{
  constexpr char c = __func__[0]; int q = c; (void)q;
  return n;
}
