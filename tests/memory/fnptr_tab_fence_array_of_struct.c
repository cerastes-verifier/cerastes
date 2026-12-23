// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R12: was `fnptr_cell_reject_array_of_struct.c` (retired)
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct ops {
  int (*cb)(int);
  int k;
};

int use(void)
{
  struct ops t[2] = {{inc, 0}, {inc, 1}};
  return t[1].k;
}
