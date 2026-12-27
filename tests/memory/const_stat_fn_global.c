// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 4 (S15, question 1526; was `negative/fnptr_cell_reject_const_global.c`, 0076 Not built): a `const` function pointer at file scope is a read-only block, and a call through it by name reads the block
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int (*const hook)(int) = inc;

int main(void)
{
  return hook(1) > 0;
}
