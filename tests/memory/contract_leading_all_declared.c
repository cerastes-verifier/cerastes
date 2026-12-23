// expect: verified
// expect: native-ok
// mode: c23, c++20
// Decision 0007, "Amendment (2026-12-23, M5b)" (question 1010), the accepted side: a contract written in front of a list in which every function
// has that contract already.  The one accepted program whose contracts go through the changed path; the caller meets it and uses its `ensures`.
#include <cerastes.h>

int g;

void aa(void) CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g) && g > 0);
void bb(void) CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g) && g > 0);
CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g) && g > 0) void aa(void), bb(void);

void caller(void) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g))
{
  g = 1;
  aa();
  g = 2;
  bb();
  CERASTES_CHECK(g > 0);
}
