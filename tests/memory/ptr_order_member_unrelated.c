// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0088 item 1e: an ordering between two complete objects is false in an annotation, so its negation holds (two locals, two globals)
// Pre-registered from record 0088 item 1 (draft), before any run of a build with Part P: verifies
#include <cerastes.h>
int g = 0;
int h = 0;

void unrelated(void)
{
  int u = 0;
  int v = 0;
  int *p = &u;
  int *q = &v;
  int *gp = &g;
  int *hp = &h;
  CERASTES_CHECK(!(p < q));
  CERASTES_CHECK(!(q < p));
  CERASTES_CHECK(!(gp < hp));
  CERASTES_CHECK(!(hp <= gp));
  (void)!p;
  (void)!q;
  (void)!gp;
  (void)!hp;
}
