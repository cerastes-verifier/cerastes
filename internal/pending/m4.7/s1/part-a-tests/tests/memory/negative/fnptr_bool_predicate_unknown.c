// expect: error check @ L19
// mode: c23, c++20
// twin: tests/memory/fnptr_bool_predicate.c
// Pins: record 0076 item 1, 6: a plain type has the empty contract: the caller learns nothing about the result
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

bool is_zero(int x)
{
  return x == 0;
}

int probe(void)
{
  bool (*pred)(int) = is_zero;
  bool b = pred(0);
  CERASTES_CHECK(b);  // <- here
  return b;
}
