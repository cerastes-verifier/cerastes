// expect: error check @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_result_guarded.c
// Pins: record 0076 item 3, 5: one implementer in the unit does not make the pointer's function known: a call through it is a call of the dispatcher with K's contract
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int two(int x)
{
  (void)x;
  return 2;
}

int probe(void)
{
  int (*p)(int) = two;
  int r = p(1);
  CERASTES_CHECK(r == 2);  // <- here
  return r;
}
