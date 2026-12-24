// expect: rejected cerastes-unsupported_declaration @ L12
// mode: c23
// c-only: the rule is for C: in C++ an `inline` function has one definition
// twin: tests/memory/fnptr_ext_inline_static.c
// Pins: a C `inline` function with external linkage and no `static` local anywhere. Another file has the external definition of `run`, which calls `f`: `again` then recurses without end, and the program verified
// Written for record 0076 item 8 (questions 835) before the code stood (test-mutator-c)
#include <cerastes.h>
#include <stddef.h>

typedef void cb_fn(void) CERASTES_ENSURES(1 == 1);

inline void run(cb_fn* f)  // <- here
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(1 == 1)
{
  (void)f;
}

static void again(void)
    CERASTES_ENSURES(1 == 1)
{
  run(again);
}

int main(void)
{
  int x = 1;
  again();
  CERASTES_CHECK(x == 1);
  return x - 1;
}
