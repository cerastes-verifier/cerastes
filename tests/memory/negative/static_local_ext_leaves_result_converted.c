// expect: rejected cerastes-unsupported_declaration @ L17
// mode: c23, c++20
// twin: tests/memory/static_local_ext_internal_result.c
// Pins: record 0076 item 19: `cfg` is converted to a pointer after its definition (`hook = cfg;`). Another file calls it through `hook`, keeps the address and has `get` return it, so the next call writes `c` through `get`'s result and `CERASTES_CHECK(c == 3)` verified where `c` is 5
// Written for record 0076 item 19 after Part S2's code (test-mutator-c)
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

typedef int* cfg_fn(void);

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

cfg_fn* hook;

void install(void)
{
  hook = cfg;
}
