// expect: error check @ L11
// mode: c23, c++20
// twin: tests/memory/lit_subscript_const.c
// Pins: "abc"[1] is claimed to be 'c' (the variable is used in the return: the C++ front end warns #550-D for a variable only cast to void)
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
int main(void)
{
  char second = "abc"[1];
  CERASTES_CHECK(second == 'c');  // <- here
  return second == 'b';
}
