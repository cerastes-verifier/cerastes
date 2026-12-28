#include <climits>
#include <cstddef>
struct S { int m; };
enum Color { Red };
int gv;
int g(int x) { return x; }
int f(int n)
{
  static const int k = sizeof(int) * 2; int q = k; (void)q;
  return n;
}
