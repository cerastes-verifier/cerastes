// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9: a global without an initializer and with internal linkage is null in `main`; after a store it is called
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int (*hook)(int);

int main(void)
{
  CERASTES_CHECK(hook == NULL);
  if (hook != NULL) {
    return hook(1);
  }
  hook = inc;
  return hook(1) > 0;
}
