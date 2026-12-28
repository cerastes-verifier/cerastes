// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 842 (record 0076, "Amended by S18"): a `#define` below the includes while a header's prototype names a parameter `N`
#include "headers/own_text_param.h"

#define N 16

int twice(int x)
{
  return 2 * x;
}

int main(void)
{
  [[maybe_unused]] int v = twice(N);
  CERASTES_CHECK(v == 32);
  return 0;
}
