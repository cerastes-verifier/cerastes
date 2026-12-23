// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (C3): the control: a function never converted, with internal linkage, keeps its `static` local across a call of a declared-only function
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

void fire(void)
    CERASTES_ENSURES(true);

static int counter(int x)
{
  static int n;
  n = 5;
  fire();
  CERASTES_CHECK(n == 5);
  return x + n * 0;
}

int main(void)
{
  return counter(1) > 0;
}
