// expect: verified
// expect: native-ok
// mode: c23, c++20
// Decision 0007, "Amendment (2026-12-23, M5b)" (question 1010): one declaration of two functions, each with its own contract behind its
// parameter list, `aa` declared before.  The caller meets both `requires` and uses `bb`'s `ensures`.
#include <cerastes.h>

int g;

void aa(void) CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g));
void aa(void) CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g)),
     bb(void) CERASTES_REQUIRES(cerastes_owns(g) && g > 1) CERASTES_ENSURES(cerastes_owns(g) && g == 5);

void caller(void) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g))
{
  g = 1;
  aa();
  g = 2;
  bb();
  CERASTES_CHECK(g == 5);
}
