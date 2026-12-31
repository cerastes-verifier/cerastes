#include <cerastes.h>
typedef int (*fn_t)(int);
int g(int a) { return a > 0 ? 1 : 0; }
struct W { fn_t h; };
struct P { fn_t h; int a; };
void f(void)
{
  struct P v[2];
  v[0].h = g; v[1].h = g; v[0].a = 1; v[1].a = 1;
  struct W w;
  w.h = g;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) { w.h = g; i = i + 1; }
  CERASTES_CHECK(v[1].h == g);
}
