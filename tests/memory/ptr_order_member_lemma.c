// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0088 item 1c: a lemma's body and a negated ordering in a lemma's contract (`!!`) have C's order of two members; a positive ordering in a lemma's contract says one array
// Pre-registered from record 0088 items 1c and 1d, before any run of the file (M4.8 session 1, test-mutator-H-3): verifies
#include <cerastes.h>

struct S {
  int x;
  int y;
};

CERASTES_LEMMA(void in_order(int *p, int *q)
    CERASTES_REQUIRES(!!(p < q))
    CERASTES_ENSURES(!!(p < q))
{
  CERASTES_CHECK(p < q);
  CERASTES_CHECK(!(q < p));
})

CERASTES_LEMMA(void in_array(int *p, int *q)
    CERASTES_REQUIRES(p <= q)
    CERASTES_ENSURES(p <= q)
{
  CERASTES_CHECK(!(q < p));
})

void use(void)
{
  struct S s = {1, 2};
  int a[2] = {0, 0};
  int *p = &s.x;
  int *q = &s.y;
  int *e = a;
  int *f = a + 1;
  CERASTES_GHOST(in_order(p, q));
  CERASTES_GHOST(in_array(e, f));
  (void)!p;
  (void)!q;
  (void)!e;
  (void)!f;
}
