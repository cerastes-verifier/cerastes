// expect: rejected cerastes-unsequenced_modification @ L26
// expect: rejected cerastes-unsequenced_modification @ L33
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_call_sequenced.c
// Pins: record 0076 item 6 (C5): an argument writes the member or the global that is the callee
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

static int (*hook)(int) = inc;

int member(void)
{
  struct ops s = {inc, 0};
  return s.cb((s.cb = NULL, 1));  // <- here
}

int global(void)
    CERASTES_REQUIRES(cerastes_owns(hook) && hook != NULL)
    CERASTES_ENSURES(r, cerastes_owns(hook))
{
  return hook((hook = NULL, 1));  // <- here
}
