#include <climits>
#include <cstddef>
struct S { int m; };
enum Color { Red };
int gv;
int g(int x) { return x; }
int f(int n)
{
  static constexpr int K[2] = {1, 2}; static constexpr int v = K[1]; int q = v; (void)q;
  return n;
}
