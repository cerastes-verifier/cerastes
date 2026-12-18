// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a #undef and a #define inside a skipped #if 0 group do not count: the definition that was in force before it ("live") is the one read
// Pre-registered from record 0075 item 2 and question 637 (Part A's array initializers share the written-literal predicate; edg-backend-c2's probe pa/m4.c) (Part C1), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
#define MSG "live"
#if 0
#undef MSG
#define MSG "skipped"
#endif
static char g[] = MSG;
int main(void)
    CERASTES_ENSURES(r, r == 'l')
{
  CERASTES_CHECK(sizeof(g) == 5 && g[1] == 'i' && g[3] == 'e' && g[4] == 0);
  return g[0];
}
