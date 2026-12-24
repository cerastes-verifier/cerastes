// expect: rejected cerastes-unsupported_declaration @ L19
// mode: c23, c++20
// twin: tests/memory/static_local_ext_internal_result.c
// Pins: record 0076 item 19: `keep(cfg())` hands the address that the internal `cfg` returns to a declared-only function without a permission. Its other file has `keep` store it and `get` return it, so the second call of `cfg` writes `c` through `get`'s result and `CERASTES_CHECK(c == 3)` verified where `c` is 5
// Written for record 0076 item 19 after Part S2's code (test-mutator-c)
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

void keep(int* p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p));

static int* cfg(void)
    CERASTES_ENSURES(r, r != NULL)
{
  static int c;  // <- here
  int* g = get();
  c = 3;
  *g = 5;
  CERASTES_CHECK(c == 3);
  return &c;
}

int main(void)
{
  keep(cfg());
  keep(cfg());
  return 0;
}
