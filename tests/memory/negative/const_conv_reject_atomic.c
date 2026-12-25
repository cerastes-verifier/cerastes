// expect: rejected cerastes-unsupported_type @ L13
// mode: c23
// c-only: C++ has no `restrict` and no `_Atomic` qualifier
// twin: tests/memory/const_conv_owns.c
// Pins: a cast that takes `const` off and puts `_Atomic` on stays refused (record 0078 item 9, 1508)
// Pre-registered from record 0078 items 2, 3, 9 and 13 (Part C), before the run of this form
#include <cerastes.h>
#include <stddef.h>

int f(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  return *(_Atomic int *)p;  // <- here
}
