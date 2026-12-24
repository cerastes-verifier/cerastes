// expect: rejected cerastes-unsupported_declaration @ L17
// mode: c23, c++20
// twin: tests/memory/static_local_ext_internal_result.c
// Pins: record 0076 item 19: `gp = cfg();` stores the address that the internal `cfg` returns in a global, which another file reads. Its `get` returns `gp`, so the second call of `cfg` writes `c` through `get`'s result and `CERASTES_CHECK(c == 3)` verified where `c` is 5
// Written for record 0076 item 19 after Part S2's code (test-mutator-c)
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int* gp;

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
  gp = cfg();
  gp = cfg();
  return 0;
}
