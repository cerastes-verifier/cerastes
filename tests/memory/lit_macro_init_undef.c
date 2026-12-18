// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a macro defined, #undef'd and defined again: the definition in force at the use is the one read, for a file-scope array and a local one (the bytes are those of "second", size 7)
// Pre-registered from record 0075 item 2 and question 637 (Part A's array initializers share the written-literal predicate; edg-backend-c2's probe pa/m1.c) (Part C1), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
#define MSG "first"
#undef MSG
#define MSG "second"
static char g[] = MSG;
int main(void)
    CERASTES_ENSURES(r, r == 230)
{
  char l[] = MSG;
  CERASTES_CHECK(sizeof(g) == 7 && sizeof(l) == 7);
  CERASTES_CHECK(g[0] == 's' && g[5] == 'd' && g[6] == 0);
  CERASTES_CHECK(l[0] == 's' && l[5] == 'd' && l[6] == 0);
  return g[0] + l[0] - 0;
}
