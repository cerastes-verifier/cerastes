// expect: error check @ L17
// mode: c23, c++20
// twin: tests/memory/lit_ptr_param_noatom.c
// Pins: the result of ignore("abc") is claimed to be 8 (the callee's postcondition says 7): the check fails; passing a literal gives the caller nothing more
// Pre-registered from record 0075 item 10 (go-c1.md D4) (Part C1), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
int ignore(const char *)
    CERASTES_ENSURES(r, r == 7)
{
  return 7;
}

int caller(void)
{
  int a = ignore("abc");
  CERASTES_CHECK(a == 8);  // <- here
  return a;
}
