#include <climits>
#include <cstddef>
struct S { int m; };
enum Color { Red };
int gv;
int g(int x) { return x; }
int f(int n)
{
  int a[sizeof(new int)]; a[0] = 0;
  return n;
}
