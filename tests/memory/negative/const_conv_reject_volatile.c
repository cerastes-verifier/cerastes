// expect: rejected cerastes-unsupported_type @ L12
// mode: c23, c++20
// twin: tests/memory/const_conv_owns.c
// Pins: a cast that takes `const` off and puts `volatile` on stays refused (record 0078 item 9, 1508): only `const` is lifted
// Pre-registered from record 0078 items 2, 3, 9 and 13 (Part C), before the run of this form
#include <cerastes.h>
#include <stddef.h>

int f(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  return *(volatile int *)p;  // <- here
}
