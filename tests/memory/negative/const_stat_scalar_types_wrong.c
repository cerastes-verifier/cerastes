// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_types.c
// Pins: the value row of an enumeration block: `E` read through `&E` is `BLUE`, not `GREEN`
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

enum color { RED, GREEN, BLUE };

static const enum color E = BLUE;

static enum color get_color(const enum color *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int main(void)
{
  enum color e = get_color(&E);
  CERASTES_CHECK(e == GREEN);  // <- here
  (void)e;
  return 0;
}
