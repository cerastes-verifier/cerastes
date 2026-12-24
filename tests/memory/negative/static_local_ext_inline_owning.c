// expect: rejected cerastes-unsupported_declaration @ L12
// mode: c23
// c-only: the rule is for C: in C++ an `inline` function has one definition
// twin: tests/memory/static_local_ext_inline_static.c
// Pins: a C `inline` function with external linkage beside an `owning` `static` pointer whose address is returned. Another file has the external definition of `tick`, which stores `&x` in the pointer: `CERASTES_CHECK(x == 5)` verified where `x` is 3
// Written for record 0076 item 8 (questions 835) before the code stood (test-mutator-c)
#include <cerastes.h>
#include <stddef.h>

int x;

inline void tick(void)  // <- here
    CERASTES_ENSURES(1 == 1)
{
}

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
