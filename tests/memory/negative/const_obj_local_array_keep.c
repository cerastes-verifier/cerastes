// expect: error lifetime @ L18
// mode: c23, c++20
// twin: tests/memory/const_obj_local_arrays.c
// Pins: a callee keeps a share of one element of a frozen array: the array scope exit at the const share fails at the `return`
// Pre-registered from record 0078 item 2 (Part L), before any run
// Part L has no `permission` twin of its own: before Part C a frozen local cannot be written without a conversion the front end or cerastes refuses
#include <cerastes.h>
#include <stddef.h>

// Another unit defines it: it keeps the share it is given.
void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int use(void)
{
  const int a[3] = {1, 2, 3};
  keep(&a[1]);
  return 0;  // <- here
}
