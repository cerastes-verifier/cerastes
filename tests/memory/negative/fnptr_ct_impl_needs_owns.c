// expect: error function-type:permission @ L21
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_impl.c
// Pins: record 0076 item 5: an implementer that needs `owns(*p)` where the type gives `reads(*p)`
#include <cerastes.h>
#include <stddef.h>

typedef void look_fn(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p));

void clear(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  *p = 0;
}

int use(void)
{
  look_fn *f = clear;  // <- here
  return f != NULL;
}
