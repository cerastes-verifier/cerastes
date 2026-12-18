// expect: error check @ L17
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/lit_macro_init_skipped_group.c
// Pins: the byte of the skipped definition is claimed ('s' of "skipped"): it never took effect
// Pre-registered from record 0075 item 2 and question 637 (Part A's array initializers share the written-literal predicate; edg-backend-c2's probe pa/m4.c) (Part C1), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
#define MSG "live"
#if 0
#undef MSG
#define MSG "skipped"
#endif
static char g[] = MSG;
int main(void)
{
  CERASTES_CHECK(g[0] == 's');  // <- here
  return g[0];
}
