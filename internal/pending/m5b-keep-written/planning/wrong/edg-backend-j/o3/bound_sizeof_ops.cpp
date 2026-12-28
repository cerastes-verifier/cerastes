#include <climits>
#include <cstddef>
struct S { int m; };
enum Color { Red };
int gv;
int g(int x) { return x; }
int f(int n)
{
  int b[4] = {}; S t = {0}; int* p = b; int a[sizeof(b) / sizeof(b[0]) + sizeof(t.m) + sizeof(*p) + sizeof(&b) + sizeof((char)n)]; a[0] = 0; (void)p;
  return n;
}
