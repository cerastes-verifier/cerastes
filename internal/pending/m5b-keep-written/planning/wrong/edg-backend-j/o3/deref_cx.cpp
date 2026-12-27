#include <climits>
#include <cstddef>
struct S { int m; };
enum Color { Red };
int gv;
int g(int x) { return x; }
int f(int n)
{
  constexpr int K[2] = {1, 2}; constexpr int v = *K + *(K + 1); int q = v; (void)q;
  return n;
}
