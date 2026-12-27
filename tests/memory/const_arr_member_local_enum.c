// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7 (S15, question 1532; was `negative/const_obj_reject_struct_enum_array.c`): a `const` structure local with an array member of an enumeration is frozen
#include <cerastes.h>

enum E { X, Y };

struct S {
  enum E e[2];
};

int f(void)
{
  const struct S m = {{X, Y}};
  return m.e[0] == X;
}
