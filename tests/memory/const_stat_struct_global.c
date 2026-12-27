// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 5 (S15, the plan's flip; was `negative/reject_struct_global_const.c`, 0044 item 8): a `const` structure global is a read-only block, and a read of a member gives the initializer's value
#include <cerastes.h>

struct S {
  int x;
  int y;
};

static const struct S k = {1, 2};

int main(void)
{
  return k.x;
}
