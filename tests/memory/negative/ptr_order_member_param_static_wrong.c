// expect: error check @ L14
// mode: c23, c++20
// twin: tests/memory/ptr_order_member_param_static.c
// Pins: 0088 item 1e and question 2345: a parameter against the first element of a static array: the parameter may lie in another member of the object that holds the array, which C orders, so the negation is not provable (it verified before record 0088)
// Pre-registered from record 0088 item 1 (M4.8 session 1, test-mutator-H-4), before any run of the file: one check error
#include <cerastes.h>

static int ga[4];

void against(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p))
{
  CERASTES_CHECK(!(p < ga));  // <- here
  /* a use in code: without one the front end calls ga unused */
  int *q = ga;
  (void)!q;
}
