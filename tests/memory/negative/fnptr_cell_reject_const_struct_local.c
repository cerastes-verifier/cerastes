// expect: rejected cerastes-unsupported_declaration @ L29
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_member_auto.c
// Pins: record 0076 Not built (S15; C6): a `static const` structure local that holds a function pointer stays refused
// Record 0078 item 2 (S15): the automatic one, at L23, is accepted
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct ops {
  int (*cb)(int);
  int k;
};

int automatic(void)
{
  const struct ops a = {inc, 0};
  return a.k;
}

int with_static(void)
{
  static const struct ops b = {inc, 0};  // <- here
  return b.k;
}
