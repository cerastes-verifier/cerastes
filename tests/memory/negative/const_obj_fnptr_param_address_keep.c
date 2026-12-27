// expect: error lifetime @ L16
// mode: c23, c++20
// twin: tests/memory/const_obj_fnptr_param_address.c
// Pins: a callee keeps a share of the frozen copy of a `const` function-pointer parameter: the scope exit at the `return` states the const share and fails
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>
#include <stddef.h>

// Another unit defines it: it keeps the share it is given.
void keep_fn(int (*const *q)(int))
    CERASTES_REQUIRES(cerastes_reads(*q));

int param(int (*const p)(int))
{
  keep_fn(&p);
  return 0;  // <- here
}
