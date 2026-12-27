// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2 (S15; was `fnptr_const_address_taken.c`, 0076 item 2): a `const` function pointer whose address is taken is accepted and frozen
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int use(void)
{
  int (*const p)(int) = inc; (void)&p;
  return p(1);
}
