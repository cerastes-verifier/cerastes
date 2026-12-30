// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0088 item 1: &p->a < &p->b of a structure given by pointer, in code and in a check; a caller with a heap block
// Pre-registered from record 0088 item 1 (draft), before any run of a build with Part P: verifies
#include <cerastes.h>
#include <stdlib.h>

struct pair {
  int a;
  int b;
};

void order(struct pair *p)
    CERASTES_REQUIRES(cerastes_owns(p->a) && cerastes_owns(p->b))
    CERASTES_ENSURES(cerastes_owns(p->a) && cerastes_owns(p->b))
{
  if (&p->a < &p->b) {
    p->a = 1;
  }
  else {
    CERASTES_CHECK(false);
  }
  CERASTES_CHECK(&p->b > &p->a);
}

int caller(void)
{
  struct pair *p = (struct pair *)malloc(sizeof(struct pair));
  if (p == NULL) {
    return 0;
  }
  p->a = 0;
  p->b = 0;
  order(p);
  free(p);
  return 1;
}
