// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7 (S15, question 1532; was `negative/const_obj_reject_struct_array_of_structs.c`): a `const` structure local with a member that is an array of structures is frozen
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

struct A {
  struct P e[2];
  int n;
};

int f(void)
{
  const struct A a = {{{1, 2}, {3, 4}}, 2};
  return a.n;
}
