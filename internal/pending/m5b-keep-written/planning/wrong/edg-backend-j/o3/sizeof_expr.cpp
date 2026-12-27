#include <climits>
#include <cstddef>
struct S { int m; };
enum Color { Red };
int gv;
int g(int x) { return x; }
int f(int n)
{
  int b[2] = {}; constexpr int v = sizeof(b[0] + 1) + alignof(int) + sizeof(!b[1]); int q = v; (void)q;
  return n;
}
