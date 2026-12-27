// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 5 (S15, the plan's flip; was `negative/reject_struct_static_const_local.c`, 0044 item 9): a `static const` structure local is a read-only block of its function
#include <cerastes.h>

struct S {
  int x;
  int y;
};

int f(void)
{
  static const struct S k = {1, 2};
  return k.x;
}
