// expect: error postcondition @ L21
// mode: c23
// c-only: `_Noreturn` is C's keyword
// twin: tests/memory/own_text_noreturn_written.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): off by one: `-1` now passes the call that never returns and breaks `r >= 0`
#include <stdlib.h>
#include "../headers/own_text_noreturn_written.h"

_Noreturn void stop_with(int code)
{
  exit(code);
}

static int checked(int x)
    CERASTES_ENSURES(r, r >= 0)
{
  if (x < -1)
  {
    stop_with(1);
  }
  return x;  // <- here
}

int main(void)
{
  [[maybe_unused]] int v = checked(3);
  CERASTES_CHECK(v >= 0);
  return 0;
}
