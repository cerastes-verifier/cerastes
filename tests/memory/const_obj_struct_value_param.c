// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2 (S15; was `reject_struct_value_const_param.c`, 0044 item 3): a `const` structure passed by value is accepted and its copy frozen
#include <cerastes.h>

struct S {
  int x;
  int y;
};

int f(const struct S s)
{
  return s.x;
}
