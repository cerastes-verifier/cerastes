// expect: error check @ L17
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_static_internal.c
// Pins: record 0076 item 8 with a contract type: the owner is exported, so the other unit's function behind the pointer may call it by name: its `static` local is unknown after the call
#include <cerastes.h>
#include <stddef.h>

typedef void hook_fn(void)
    CERASTES_ENSURES(true);

int count_up(hook_fn *h)
    CERASTES_REQUIRES(h != NULL)
{
  static int n = 0;
  n = 1;
  h();
  CERASTES_CHECK(n == 1);  // <- here
  return n;
}
