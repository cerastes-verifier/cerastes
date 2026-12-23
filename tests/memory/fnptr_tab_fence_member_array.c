// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R12: was `fnptr_cell_reject_member_array.c` (retired)
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct table {
  int (*f[2])(int);
  int n;
};

int use(void)
{
  struct table t;
  t.n = 0;
  return t.n;
}
