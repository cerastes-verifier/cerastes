#include <climits>
#include <cstddef>
struct S { int m; };
enum Color { Red };
int gv;
int g(int x) { return x; }
int f(int n)
{
  constexpr int K[2] = {1, 2}; static_assert(K[0] == 1);
  return n;
}
