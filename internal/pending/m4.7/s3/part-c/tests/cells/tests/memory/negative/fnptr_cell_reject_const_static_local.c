// expect: rejected cerastes-unsupported_declaration @ L17
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_static_local.c
// Pins: record 0076 Not built (S15): a `static const` function-pointer local (the refusal every `static const` scalar local has, record 0041 item 2)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int use(void)
{
  static int (*const p)(int) = inc;  // <- here
  return p(1);
}
