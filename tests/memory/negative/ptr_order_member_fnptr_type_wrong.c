// expect: error precondition @ L30
// mode: c23, c++20
// twin: tests/memory/ptr_order_member_fnptr_type.c
// Pins: record 0088 item 1c: a call through the pointer meets the type's positive ordering, which says one array, although the converted function's own `!!(p <= q)` would take the two members
// Pre-registered from record 0088 items 1c and 1d, before any run of the file (M4.8 session 1, test-mutator-H-3): one precondition error at the call through the pointer
#include <cerastes.h>
#include <stddef.h>

struct S {
  int x;
  int y;
};

typedef int order_fn(int *p, int *q)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q) && p <= q)
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_reads(*q) && r == 1);

int le(int *p, int *q)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q) && !!(p <= q))
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_reads(*q) && r == 1)
{
  return p <= q;
}

int through(order_fn *f)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(r, r == 1)
{
  struct S s = {1, 2};
  return f(&s.x, &s.y);  // <- here
}

void use(void)
{
  int direct = through(le);
  CERASTES_CHECK(direct == 1);
  (void)!direct;
}
