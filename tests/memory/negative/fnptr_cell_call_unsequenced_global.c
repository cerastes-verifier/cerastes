// expect: error unsequenced @ L27
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_call_sequenced.c
// Pins: record 0076 item 6 (C5): an argument's call may write the global read as the callee, in no order C fixes (UNSURE: the column's line when the callee and the argument are on one line: it is this line)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int (*hook)(int) = inc;

static int reset(void)
    CERASTES_REQUIRES(cerastes_owns(hook))
    CERASTES_ENSURES(r, cerastes_owns(hook) && hook == inc && r == 1)
{
  hook = inc;
  return 1;
}

int main(void)
{
  return hook(reset()) > 0;  // <- here
}
