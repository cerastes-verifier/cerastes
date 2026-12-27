// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 5 (S15, question 1527; was `negative/fnptr_cell_reject_const_struct_local.c`, 0076 Not built): a `static const` structure local that holds a function pointer is a read-only block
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

int automatic(void)
{
  const struct ops a = {inc, 0};
  return a.k;
}

int with_static(void)
{
  static const struct ops b = {inc, 0};
  return b.k;
}
