#include <climits>
#include <cstddef>
struct S { int m; };
enum Color { Red };
int gv;
int g(int x) { return x; }
int f(int n)
{
  constexpr int k = 3; constexpr int kk = k * 2 + static_cast<int>(Red); int q = kk; (void)q;
  return n;
}
