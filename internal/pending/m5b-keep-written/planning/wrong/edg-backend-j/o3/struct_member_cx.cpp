#include <climits>
#include <cstddef>
struct S { int m; };
enum Color { Red };
int gv;
int g(int x) { return x; }
int f(int n)
{
  constexpr S t = {3}; constexpr int v = t.m + 1; int q = v; (void)q;
  return n;
}
