// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R12: was `fnptr_cell_reject_member_array_of_struct.c` (retired)
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct ops {
  int (*cb)(int);
  int k;
};

struct table {
  struct ops ops[2];
  int n;
};

int use(void)
{
  struct table t;
  t.n = 0;
  return t.n;
}
