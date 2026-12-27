// expect: error lifetime @ L17
// mode: c23, c++20
// twin: tests/memory/const_obj_param_copy.c
// Pins: a callee keeps a share of the frozen copy of a `const` parameter
// Pre-registered from record 0078 item 2 (Part L), before any run
// Part L has no `permission` twin of its own: before Part C a frozen local cannot be written without a conversion the front end or cerastes refuses
#include <cerastes.h>
#include <stddef.h>

// Another unit defines it: it keeps the share it is given.
void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int use(const int x)
{
  keep(&x);
  return 0;  // <- here
}
