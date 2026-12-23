// expect: verified
// expect: native-ok
// mode: c23
// c-only: C++ externals are unknown in `main` (record 0041 item 3)
// Pins: record 0076 item 9: record 0041 item 3: a C external with an initializer is known in `main`
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int (*hook)(int) = inc;

int main(void)
{
  CERASTES_CHECK(hook == inc);
  return hook(1) > 0;
}
