// expect: error check @ L12
// mode: c23, c++20
// twin: tests/memory/lit_macro_user_array_init.c
// Pins: the second byte of a macro-initialized array is claimed to be 99
// Pre-registered from record 0075 items 2 and 8 (question 637) (Part C1), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
#define S "abc"
int init(void)
{
  char a[] = S;
  CERASTES_CHECK(a[1] == 99);  // <- here
  return a[0];
}
