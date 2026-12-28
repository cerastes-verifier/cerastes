// expect: verified
// expect: native-ok
// mode: c23
// c-only: `_Noreturn` is C's keyword
// Pins: question 1718 (record 0076, "Amended by S18", item 27): the header itself writes `_Noreturn`: the way out, and every file's calls take the function never to return
#include <stdlib.h>
#include "headers/own_text_noreturn_written.h"

_Noreturn void stop_with(int code)
{
  exit(code);
}

static int checked(int x)
    CERASTES_ENSURES(r, r >= 0)
{
  if (x < 0)
  {
    stop_with(1);
  }
  return x;
}

int main(void)
{
  [[maybe_unused]] int v = checked(3);
  CERASTES_CHECK(v >= 0);
  return 0;
}
