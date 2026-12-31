// right
#include <cerastes.h>
struct P { int x; int y; };

struct R { double d; float f; char c; bool b; int *p; unsigned long long u; };
int tail(double nan0)
{
  int q = 3;
  struct R v[3] = {{nan0, 1.0f, 'a', true, &q, 1ull}, {1.0, 1.0f, 'a', true, &q, 1ull}, {1.0, 1.0f, 'a', true, &q, 1ull}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { v[i].d = 2.0; v[i].f = 2.0f; v[i].c = 'b'; v[i].b = false; v[i].p = nullptr; v[i].u = 2ull; i++; }
  CERASTES_CHECK(v[0].c == 'a' && v[0].b && v[0].p == &q && v[0].u == 1ull);
  return *v[0].p;
}
