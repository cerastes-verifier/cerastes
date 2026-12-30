// expect: error check @ L19
// mode: c23, c++20
// twin: tests/memory/ptr_order_member_heap.c
// Pins: 0088 item 1a: the later member is not below
// Pre-registered from record 0088 item 1 (draft), before any run of a build with Part P: one check error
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
  CERASTES_CHECK(&p->b < &p->a);  // <- here
}
