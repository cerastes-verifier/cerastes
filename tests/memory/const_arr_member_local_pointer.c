// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7 (S15, question 1532; was `negative/const_obj_reject_struct_pointer_array.c`): a `const` structure local with an array member of object pointers is frozen
#include <cerastes.h>
#include <stddef.h>

struct S {
  int *p[2];
};

int f(void)
{
  const struct S m = {{NULL, NULL}};
  return m.p[0] == NULL;
}
