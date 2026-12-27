// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7 (S15, question 1532; was `negative/const_obj_reject_matrix_local.c`): a `const` matrix local is frozen and read
#include <cerastes.h>
#include <stddef.h>

int f(void)
{
  const int m[2][2] = {{1, 2}, {3, 4}};
  return m[1][0];
}
