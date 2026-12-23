// expect: error permission @ L16
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_permissions.c
// Pins: record 0076 item 6: the type needs `owns(*p)`, the caller holds only `reads(*q)`: `permission` at the call through the pointer
#include <cerastes.h>
#include <stddef.h>

typedef void step_op(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && *p >= 0 && *p < 1000)
    CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1);

void once(step_op *f, int *q)
    CERASTES_REQUIRES(f != NULL && cerastes_reads(*q) && *q == 0)
    CERASTES_ENSURES(cerastes_reads(*q))
{
  f(q);  // <- here
}
