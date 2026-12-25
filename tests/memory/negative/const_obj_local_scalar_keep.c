// expect: error lifetime @ L18
// mode: c23, c++20
// twin: tests/memory/const_obj_local_scalar.c
// Pins: a callee keeps a share of a frozen scalar: the scope exit states the const share and fails at the `return`
// Pre-registered from record 0078 item 2 (Part L), before any run
// Part L has no `permission` twin of its own: before Part C a frozen local cannot be written without a conversion the front end or cerastes refuses
#include <cerastes.h>
#include <stddef.h>

// Another unit defines it: it keeps the share it is given.
void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int use(void)
{
  const int k = 7;
  keep(&k);
  return 0;  // <- here
}
