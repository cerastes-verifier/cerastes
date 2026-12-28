#include <climits>
#include <cstddef>
struct S { int m; };
enum Color { Red };
int gv;
int g(int x) { return x; }
int f(int n)
{
  constexpr int v = INT_MAX - 1; int q = v; (void)q;
  return n;
}
