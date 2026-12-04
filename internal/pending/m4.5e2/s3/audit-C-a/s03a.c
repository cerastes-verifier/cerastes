// audit C-a: the value forms over structures in a CHECK
#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
int chk(void) {
  struct P v[3] = {{0, 0}, {0, 0}, {0, 0}}; struct P *p = v; struct P *q = v + 1;
  CERASTES_CHECK(q == p + 1);
  CERASTES_CHECK(p < q && q - p == 1);
  CERASTES_CHECK(q != p + 4);      // L8 must fail: out-of-bounds
  return v[0].x;
}
