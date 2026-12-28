#include <climits>
#include <cstddef>
struct S { int m; };
enum Color { Red };
int gv;
int g(int x) { return x; }
int f(int n)
{
  constexpr int K[2] = {1, 2}; int a[K[1] + 1]; a[0] = 0; (void)a[0];
  return n;
}
