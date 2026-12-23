// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9 (was `fnptr_fence_static_local.c`): a `static` local of a function pointer type is read and compared
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(void)
{
  static int (*p)(int);
  return p != NULL;
}
