#include <climits>
#include <cstddef>
struct S { int m; };
enum Color { Red };
int gv;
int g(int x) { return x; }
int f(int n)
{
  constexpr int v = __LINE__ + 1; int q = v; (void)q;
  return n;
}
