// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9: an external global without an initializer is unknown in `main`: any value of the type (item 3: a function another unit converted, trusted); a guarded call
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int (*hook)(int);

int main(void)
{
  if (hook != NULL) {
    int r = hook(1);
    return r > 0;
  }
  hook = inc;
  return hook(1) > 0;
}
