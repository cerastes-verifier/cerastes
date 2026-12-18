// expect: error check @ L15
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/lit_macro_init_undef.c
// Pins: the first definition's byte is claimed ('f' of "first"): the array holds the definition in force, "second"
// Pre-registered from record 0075 item 2 and question 637 (Part A's array initializers share the written-literal predicate; edg-backend-c2's probe pa/m1.c) (Part C1), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
#define MSG "first"
#undef MSG
#define MSG "second"
static char g[] = MSG;
int main(void)
{
  CERASTES_CHECK(g[0] == 'f');  // <- here
  return g[0];
}
