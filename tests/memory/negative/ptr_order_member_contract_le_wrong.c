// expect: error precondition @ L52
// mode: c23, c++20
// twin: tests/memory/ptr_order_member_contract.c
// Pins: 0088 item 1c and 'Why it is sound': a positive ordering keeps saying 'one array' (fail closed; CH2O defines it)
// Pre-registered from record 0088 item 1 (draft), before any run of a build with Part P: one precondition error at the call (as today)
#include <cerastes.h>

struct S {
  int x;
  int y;
};

void not_below(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && !(p < q))
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{
  CERASTES_CHECK(!(p < q));
  (void)p;
  (void)q;
}

void chosen(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && ((p < q) ? n == 1 : n == 2))
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{
  (void)p;
  (void)q;
  (void)n;
}

void one_array(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q)
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{
  CERASTES_CHECK(!(q < p));
  (void)p;
  (void)q;
}

void either(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && (p < q || n == 1))
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{
  (void)p;
  (void)q;
  (void)n;
}

void callers(void)
{
  struct S s = {1, 2};
  one_array(&s.x, &s.y);  // <- here
}
