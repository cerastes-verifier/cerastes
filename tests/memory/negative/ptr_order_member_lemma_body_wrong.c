// expect: error check @ L17
// mode: c23, c++20
// twin: tests/memory/ptr_order_member_lemma.c
// Pins: record 0088 item 1c: in a lemma's body an ordering has C's order, so the negation of an ordering that holds by declaration order is false
// Pre-registered from record 0088 items 1c and 1d, before any run of the file (M4.8 session 1, test-mutator-H-3): one check error at the lemma body's check
#include <cerastes.h>

struct S {
  int x;
  int y;
};

CERASTES_LEMMA(void in_order(int *p, int *q)
    CERASTES_REQUIRES(!!(p < q))
    CERASTES_ENSURES(!!(p < q))
{
  CERASTES_CHECK(!(p < q));  // <- here
})

void use(void)
{
  struct S s = {1, 2};
  int *p = &s.x;
  int *q = &s.y;
  CERASTES_GHOST(in_order(p, q));
  (void)!p;
  (void)!q;
}
