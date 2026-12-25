// expect: error lifetime @ L19
// mode: c23, c++20
// twin: tests/memory/const_obj_local_arrays.c
// Pins: the same at the closing brace of a block: a frozen array leaving its block
// Pre-registered from record 0078 item 2 (Part L), before any run
// Part L has no `permission` twin of its own: before Part C a frozen local cannot be written without a conversion the front end or cerastes refuses
#include <cerastes.h>
#include <stddef.h>

// Another unit defines it: it keeps the share it is given.
void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

void use(void)
{
  {
    const int a[2] = {1, 2};
    keep(&a[0]);
  }  // <- here
}
