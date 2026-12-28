// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7 (S15, question 1532; was `negative/const_obj_reject_struct_rows.c`): a `const` structure local with a member that is an array of rows is frozen
#include <cerastes.h>
#include <stddef.h>

struct M {
  int m[2][2];
  int n;
};

int f(void)
{
  const struct M a = {{{1, 2}, {3, 4}}, 2};
  return a.n;
}
