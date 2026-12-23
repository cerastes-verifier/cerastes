// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9 (was `fnptr_fence_address_taken.c`): a function pointer local whose address is taken is a cell, read by name
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(void)
{
  int (*p)(int) = NULL; (void)&p;
  return p != NULL;
}
