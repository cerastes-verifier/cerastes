// expect: verified
// expect: native-ok
// mode: c23
// c-only: the must-fail side is C only
// Pins: question 842 (record 0076, "Amended by S18"): a `#define` of a name that a system header holds, written below the includes: the way out
#include <string.h>
#include "headers/own_text_api.h"
#define N 3

int cap(void)
{
  return N;
}

int main(void)
{
  [[maybe_unused]] int v = cap();
  CERASTES_CHECK(v == 3);
  return 0;
}
