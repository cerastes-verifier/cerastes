// expect: error precondition @ L24
// mode: c23, c++20
// twin: tests/memory/ptr_order_member_lemma.c
// Pins: record 0088 item 1c: a positive ordering in a lemma's contract says one array, false for two members of one structure
// Pre-registered from record 0088 items 1c and 1d, before any run of the file (M4.8 session 1, test-mutator-H-3): one precondition error at the lemma call
#include <cerastes.h>

struct S {
  int x;
  int y;
};

CERASTES_LEMMA(void in_array(int *p, int *q)
    CERASTES_REQUIRES(p <= q)
    CERASTES_ENSURES(p <= q)
{
})

void use(void)
{
  struct S s = {1, 2};
  int *p = &s.x;
  int *q = &s.y;
  CERASTES_GHOST(in_array(p, q));  // <- here
  (void)!p;
  (void)!q;
}
