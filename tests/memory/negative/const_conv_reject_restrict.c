// expect: rejected cerastes-unsupported_type @ L13
// mode: c23
// c-only: C++ has no `restrict` and no `_Atomic` qualifier
// twin: tests/memory/const_conv_ptrptr.c
// Pins: a cast that takes `const` off the pointee and puts `restrict` below it stays refused (record 0078 item 9, 1508)
// Pre-registered from record 0078 items 2, 3, 9 and 13 (Part C), before the run of this form
#include <cerastes.h>
#include <stddef.h>

int f(int *const *pp)
    CERASTES_REQUIRES(cerastes_reads(*pp) && cerastes_reads(**pp))
{
  int *restrict *q = (int *restrict *)pp;  // <- here
  return **q;
}
