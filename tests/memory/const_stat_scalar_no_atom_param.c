// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `&K` as the argument of a parameter without an atom (the callee may not use it: it reads and tests nothing)
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;

static int ignore([[maybe_unused]] const int *p)
    CERASTES_ENSURES(r, r == 7)
{
  return 7;
}

int holder(void)
    CERASTES_ENSURES(r, r == 7)
{
  return ignore(&K);
}

int main(void)
{
  int a = holder();
  int b = ignore(&K);
  CERASTES_CHECK(a == 7 && b == 7);
  (void)(a + b);
  return 0;
}
