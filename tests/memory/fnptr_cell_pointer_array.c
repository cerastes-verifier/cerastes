// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: C9.3: an array of pointers to structures that hold a function pointer is accepted: no cell is in the array (UNSURE: the array of structure pointers beside the cells)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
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
  struct ops a = {inc, 0};
  struct ops b = {inc, 1};
  struct ops *t[2] = {&a, &b};
  return t[1]->cb(t[0]->k) > 0;
}
