// expect: verified
// expect: native-ok
// Decision 0007, "Amendment (2026-12-23, M5b)" (question 1010), the C++ spellings (`cerastes::owns`, `::g`): one declaration of two
// functions, each with its own contract behind its parameter list, `aa` declared before.  The caller meets both and uses `bb`'s `ensures`.
#include <cerastes.h>

int g;

void aa() CERASTES_REQUIRES(cerastes::owns(::g) && ::g > 0) CERASTES_ENSURES(cerastes::owns(::g));
void aa() CERASTES_REQUIRES(cerastes::owns(::g) && ::g > 0) CERASTES_ENSURES(cerastes::owns(::g)),
     bb() CERASTES_REQUIRES(cerastes::owns(::g) && ::g > 1) CERASTES_ENSURES(cerastes::owns(::g) && ::g == 5);

void caller() CERASTES_REQUIRES(cerastes::owns(::g)) CERASTES_ENSURES(cerastes::owns(::g))
{
  g = 1;
  aa();
  g = 2;
  bb();
  CERASTES_CHECK(g == 5);
}
