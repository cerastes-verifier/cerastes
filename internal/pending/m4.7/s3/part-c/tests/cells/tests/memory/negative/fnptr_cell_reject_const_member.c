// expect: rejected cerastes-unsupported_declaration @ L16
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_member_auto.c
// Pins: record 0076 Not built (S15): a `const` function-pointer member (the refusal every `const` member has, record 0043 item 2)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct ops {
  int (*const cb)(int);  // <- here
  int k;
};

int use(void)
{
  struct ops a = {inc, 0};
  return a.cb(1) + a.k;
}
