// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7 (S15, question 1535; was `negative/const_array_reject_matrix.c`): a `static const` matrix is read-only storage, and a function reads its cells
#include <cerastes.h>
#include <stddef.h>
static const int M[2][2] = {{1, 2}, {3, 4}};

int use(void)
{
  return M[0][0] + M[0][1] + M[1][0] + M[1][1];
}
