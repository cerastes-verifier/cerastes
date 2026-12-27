// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7 (S15, question 1532; was `negative/const_obj_reject_struct_bool_array.c`): a `const` structure with an array member of `bool` is frozen as a local and as a by-value parameter
#include <cerastes.h>

struct B {
  bool b[2];
};

int local(void)
{
  const struct B m = {{true, false}};
  return m.b[0];
}

int param(const struct B m)
{
  return m.b[0];
}
