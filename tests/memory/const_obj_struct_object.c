// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2 (S15; was `reject_struct_const_object.c`, 0043 audit S4): a `const` structure local is accepted and frozen
#include <cerastes.h>

struct S {
  int x;
  int y;
};

int const_local(void)
{
  const struct S s = {1, 2};
  return s.x;
}
