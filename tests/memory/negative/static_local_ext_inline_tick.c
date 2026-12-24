// expect: rejected cerastes-unsupported_declaration @ L9
// mode: c23
// c-only: the rule is for C: in C++ an `inline` function has one definition
// twin: tests/memory/static_local_ext_inline_static.c
// Pins: a C `inline` function with external linkage and a body. Another file has the external definition of `tick`, which calls `count` back once, and at -O0 both compilers call it: `CERASTES_CHECK(s == 3)` verified where `s` is 0
// Written for record 0076 item 8 (questions 835) before the code stood (test-mutator-c)
#include <cerastes.h>

inline void tick(void)  // <- here
    CERASTES_ENSURES(1 == 1)
{
}

int count(void)
    CERASTES_ENSURES(r, r == 3 || r == 0)
{
  static int s;
  s = 3;
  tick();
  CERASTES_CHECK(s == 3);
  int v = s;
  s = 0;
  return v;
}
