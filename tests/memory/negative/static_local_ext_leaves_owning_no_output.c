// expect: rejected cerastes-unsupported_declaration @ L18
// mode: c23, c++20
// twin: tests/memory/static_local_ext_owning_stays.c
// Pins: record 0076 item 19 (question 828), case (1): an `owning` `static` pointer whose address leaves (`return &t`), beside the declared-only `tick`, which carries its atom and has no output at all. The other file of `tick` has `if (kept) *kept = &x;` with `kept` the returned address, so the call stores the address of `x` in `t`, the atom gives back "the block of `t`", and `CERASTES_CHECK(x == 5)` verified where `x` is 3
// Pre-registered from record 0076 item 19 as Part S2 rewrites it, before its code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

int x;

void tick(void)
    CERASTES_ENSURES(1 == 1);

int** where(void)
    CERASTES_REQUIRES(cerastes_owns(x))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(x))
{
  CERASTES_OWNING static int* t = NULL;
  tick();
  if (t != NULL)
  {
    x = 5;
    *t = 3;
    CERASTES_CHECK(x == 5);
  }
  return &t;
}
