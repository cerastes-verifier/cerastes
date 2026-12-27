// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 5 (S15, question 1526; was `negative/fnptr_cell_reject_const_struct_global.c`, 0076 Not built): a `const` structure global that holds a function pointer is a read-only block, and the call through the member reads its value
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

static const struct ops table = {inc, 0};

int main(void)
{
  return table.cb(1) + table.k;
}
